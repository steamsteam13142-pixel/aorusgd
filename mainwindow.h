#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSet>
#include <QString>

class QLineEdit;
class QVBoxLayout;
class QPushButton;
class QCheckBox;
class QLabel;
class QScrollArea;
struct FeatureInfo;
struct FeatureOption;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void buildSidebar();
    void showTab(const QString &tab);
    void rebuildCards();
    void applyTheme(const QString &theme);
    void buildThemeSettings(const QString &query);

    // Builds the top-level card for a feature (arrow only drawn if it has misc options).
    QWidget *makeFeatureCard(const FeatureInfo &feature, bool forceExpand);

    // Builds one row for a misc option, recursing into its own sub-options if it has any.
    QWidget *makeOptionRow(const FeatureOption &option, const QString &parentKey, int depth, bool forceExpand);

    // Shared "UI" checkbox used by both cards and option rows (saves a local QSettings bool only).
    QCheckBox *makeToggle(const QString &settingsKey);

    // Whether this feature/option (by its expand key) or anything nested under it matches the query.
    static bool optionMatches(const FeatureOption &option, const QString &query);
    static bool featureMatches(const FeatureInfo &feature, const QString &query);

    QWidget *m_sidebar;
    QWidget *m_content;
    QVBoxLayout *m_cardsLayout;
    QLineEdit *m_search;
    QLabel *m_title;
    QLabel *m_count;
    QString m_currentTab;
    QString m_theme;
    QStringList m_tabs;
    QSet<QString> m_expanded; // expand-key set for manually expanded cards/options (persists across searches)
};

#endif
