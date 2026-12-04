#include "ThemeStoreDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryFile>
#include <QDir>

#include "Application.h"
#include "MMCZip.h"
#include "ui/themes/ThemeManager.h"

// Заміни на raw-посилання на твій themes.json у GitHub
static const QString kThemesCatalogUrl =
    QStringLiteral("https://raw.githubusercontent.com/YOUR_USER/SnowMC-Themes/main/themes.json");

ThemeStoreDialog::ThemeStoreDialog(QWidget* parent)
    : QDialog(parent), m_net(new QNetworkAccessManager(this))
{
    setWindowTitle(tr("SnowMC Theme Store"));
    resize(720, 460);

    auto* mainLayout = new QVBoxLayout(this);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("Search themes by name or author..."));
    mainLayout->addWidget(m_searchEdit);

    auto* splitter = new QSplitter(Qt::Horizontal, this);

    m_listWidget = new QListWidget(splitter);
    m_listWidget->setMinimumWidth(260);

    auto* detailsWidget = new QWidget(splitter);
    auto* detailsLayout = new QVBoxLayout(detailsWidget);
    m_descriptionLabel = new QLabel(tr("Select a theme from the list to view details."), detailsWidget);
    m_descriptionLabel->setWordWrap(true);
    m_descriptionLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    detailsLayout->addWidget(m_descriptionLabel, 1);

    splitter->addWidget(m_listWidget);
    splitter->addWidget(detailsWidget);
    splitter->setStretchFactor(1, 1);
    mainLayout->addWidget(splitter, 1);

    auto* bottomLayout = new QHBoxLayout();
    m_statusLabel = new QLabel(tr("Loading catalog..."), this);
    m_installButton = new QPushButton(tr("Install"), this);
    m_installButton->setEnabled(false);

    auto* closeButton = new QPushButton(tr("Close"), this);

    bottomLayout->addWidget(m_statusLabel, 1);
    bottomLayout->addWidget(m_installButton);
    bottomLayout->addWidget(closeButton);
    mainLayout->addLayout(bottomLayout);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &ThemeStoreDialog::filterList);
    connect(m_listWidget, &QListWidget::currentRowChanged, this, &ThemeStoreDialog::onSelectionChanged);
    connect(m_installButton, &QPushButton::clicked, this, &ThemeStoreDialog::installSelectedTheme);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    fetchCatalog();
}

void ThemeStoreDialog::fetchCatalog()
{
    QNetworkRequest req{ QUrl(kThemesCatalogUrl) };
    req.setHeader(QNetworkRequest::UserAgentHeader, "SnowMC-Launcher");

    auto* reply = m_net->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            m_statusLabel->setText(tr("Failed to load themes: %1").arg(reply->errorString()));
            return;
        }

        const auto doc = QJsonDocument::fromJson(reply->readAll());
        if (!doc.isArray()) {
            m_statusLabel->setText(tr("Invalid themes.json format."));
            return;
        }

        m_themes = doc.array();
        m_statusLabel->setText(tr("Loaded %1 theme(s).").arg(m_themes.size()));
        populateList();
    });
}

void ThemeStoreDialog::populateList(const QString& filter)
{
    m_listWidget->clear();
    const QString query = filter.trimmed().toLower();

    for (int i = 0; i < m_themes.size(); ++i) {
        const auto obj = m_themes[i].toObject();
        const QString name = obj.value("name").toString();
        const QString author = obj.value("author").toString();
        const QString type = obj.value("type").toString("widget");

        if (!query.isEmpty() && !name.toLower().contains(query) && !author.toLower().contains(query)) {
            continue;
        }

        auto* item = new QListWidgetItem(QString("%1  [%2] — by %3").arg(name, type, author));
        item->setData(Qt::UserRole, i);
        m_listWidget->addItem(item);
    }
}

void ThemeStoreDialog::filterList(const QString& query)
{
    populateList(query);
}

void ThemeStoreDialog::onSelectionChanged()
{
    auto* item = m_listWidget->currentItem();
    if (!item) {
        m_installButton->setEnabled(false);
        return;
    }

    const int idx = item->data(Qt::UserRole).toInt();
    const auto obj = m_themes[idx].toObject();

    const QString html = QString("<h3>%1</h3><p><b>Author:</b> %2<br><b>Type:</b> %3</p><p>%4</p>")
                             .arg(obj.value("name").toString().toHtmlEscaped(),
                                  obj.value("author").toString().toHtmlEscaped(),
                                  obj.value("type").toString("widget").toHtmlEscaped(),
                                  obj.value("description").toString().toHtmlEscaped());

    m_descriptionLabel->setText(html);
    m_installButton->setEnabled(true);
}

void ThemeStoreDialog::installSelectedTheme()
{
    auto* item = m_listWidget->currentItem();
    if (!item)
        return;

    const int idx = item->data(Qt::UserRole).toInt();
    const auto obj = m_themes[idx].toObject();
    const QString zipUrl = obj.value("zip_url").toString();
    const QString type = obj.value("type").toString("widget");

    m_installButton->setEnabled(false);
    m_statusLabel->setText(tr("Downloading %1...").arg(obj.value("name").toString()));

    QNetworkRequest req{ QUrl(zipUrl) };
    req.setHeader(QNetworkRequest::UserAgentHeader, "SnowMC-Launcher");

    auto* reply = m_net->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply, type]() {
        reply->deleteLater();
        m_installButton->setEnabled(true);

        if (reply->error() != QNetworkReply::NoError) {
            m_statusLabel->setText(tr("Download error: %1").arg(reply->errorString()));
            return;
        }

        QTemporaryFile tempZip;
        if (!tempZip.open()) {
            m_statusLabel->setText(tr("Failed to create temporary file."));
            return;
        }
        tempZip.write(reply->readAll());
        tempZip.flush();

        QDir targetDir;
        if (type == "icon") {
            targetDir = APPLICATION->themeManager()->getIconThemesFolder();
        } else if (type == "cat") {
            targetDir = APPLICATION->themeManager()->getCatPacksFolder();
        } else {
            targetDir = APPLICATION->themeManager()->getApplicationThemesFolder();
        }

        targetDir.mkpath(".");
        if (!MMCZip::extractDir(tempZip.fileName(), targetDir.path())) {
            m_statusLabel->setText(tr("Failed to extract theme archive."));
            return;
        }

        m_statusLabel->setText(tr("Theme installed successfully!"));
        emit themeInstalled();
    });
}