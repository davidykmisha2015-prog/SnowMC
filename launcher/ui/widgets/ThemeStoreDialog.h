#pragma once

#include <QDialog>
#include <QJsonArray>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QNetworkAccessManager>

class ThemeStoreDialog : public QDialog {
    Q_OBJECT

public:
    explicit ThemeStoreDialog(QWidget* parent = nullptr);

signals:
    void themeInstalled();

private slots:
    void fetchCatalog();
    void filterList(const QString& query);
    void onSelectionChanged();
    void installSelectedTheme();

private:
    void populateList(const QString& filter = QString());

    QNetworkAccessManager* m_net;
    QJsonArray m_themes;

    QLineEdit* m_searchEdit;
    QListWidget* m_listWidget;
    QLabel* m_descriptionLabel;
    QLabel* m_statusLabel;
    QPushButton* m_installButton;
};