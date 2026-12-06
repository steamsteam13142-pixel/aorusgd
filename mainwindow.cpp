#include "mainwindow.h"
#include "featurecatalog.h"

#include <QApplication>
#include <QColor>
#include <QEasingCurve>
#include <QPainter>
#include <QVariantAnimation>
#include <QCheckBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSettings>
#include <QStyle>
#include <QVBoxLayout>
#include <QWidget>

// A real switch, with an animated thumb rather than a static checkbox indicator.
class AnimatedToggle : public QCheckBox
{
public:
    explicit AnimatedToggle(const QColor &accent, QWidget *parent = nullptr)
        : QCheckBox(parent), m_progress(0), m_accent(accent), m_animation(new QVariantAnimation(this))
    {
        setFixedSize(42, 24);
        m_animation->setDuration(180);
        m_animation->setEasingCurve(QEasingCurve::OutCubic);
        connect(m_animation, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
            m_progress = value.toReal();
            update();
        });
        connect(this, &QCheckBox::toggled, this, [this](bool checked) {
            m_animation->stop();
            m_animation->setStartValue(m_progress);
            m_animation->setEndValue(checked ? 1.0 : 0.0);
            m_animation->start();
        });
    }

    void setInitialChecked(bool checked)
    {
        setChecked(checked);
        m_animation->stop();
        m_progress = checked ? 1.0 : 0.0;
        update();
    }

protected:
    bool hitButton(const QPoint &pos) const override { return rect().contains(pos); }

    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QColor off("#344254");
        QColor track;
        track.setRgbF(off.redF() + (m_accent.redF() - off.redF()) * m_progress,
                      off.greenF() + (m_accent.greenF() - off.greenF()) * m_progress,
                      off.blueF() + (m_accent.blueF() - off.blueF()) * m_progress);
        painter.setPen(Qt::NoPen);
        painter.setBrush(track);
        painter.drawRoundedRect(QRectF(1, 2, 40, 20), 10, 10);
        painter.setBrush(Qt::white);
        painter.drawEllipse(QRectF(3 + 20 * m_progress, 4, 16, 16));
        if (hasFocus()) {
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(m_accent, 1));
            painter.drawRoundedRect(QRectF(0.5, 1.5, 41, 21), 10.5, 10.5);
        }
    }
private:
    qreal m_progress;
    QColor m_accent;
    QVariantAnimation *m_animation;
};

static QColor themeAccent(const QString &theme)
{
    if (theme == "Cherry") return QColor("#f05b72");
    if (theme == "Green") return QColor("#4ed99b");
    if (theme == "Yellow") return QColor("#e9c85a");
    if (theme == "Grey") return QColor("#a9b6c6");
    return QColor("#3295ff");
}

static const char *STYLE = R"(
QMainWindow, QWidget { background: #0a111d; color: #e8f1ff; font-family: "Segoe UI"; font-size: 10pt; }
QFrame#Sidebar { background: #0e1928; border-right: 1px solid #20334b; }
QLabel#Brand { color: #f3f8ff; font-size: 21pt; font-weight: 800; letter-spacing: 2px; }
QLabel#SubBrand { color: #6683a5; font-size: 8pt; letter-spacing: 2px; }
QLabel#Section { color: #5d7898; font-size: 8pt; font-weight: 700; letter-spacing: 2px; }
QPushButton#Nav { text-align: left; border: 1px solid transparent; border-radius: 9px; padding: 9px 12px; color: #91a5bf; background: transparent; font-weight: 600; }
QPushButton#Nav:hover { background: #152840; color: #ffffff; }
QPushButton#Nav[active="true"] { background: #123b68; color: white; border: 1px solid #32699d; border-left: 3px solid #3295ff; }
QFrame#Header { background: #0e1928; border-bottom: 1px solid #20334b; }
QLabel#Title { font-size: 19pt; font-weight: 750; color: #f1f6ff; }
QLabel#Muted { color: #8298b4; font-size: 8pt; }
QLineEdit#Search { background: #111f31; border: 1px solid #29415e; border-radius: 7px; padding: 10px; min-width: 210px; color: #eaf4ff; }
QLineEdit#Search:focus { border: 1px solid #3295ff; }
QFrame#Card { background: #101d2d; border: 1px solid #203750; border-radius: 9px; }
QFrame#Card:hover { border: 1px solid #32699d; }
QLabel#FeatureName { font-weight: 700; color: #eaf3ff; }
QLabel#Description { color: #8ba0ba; font-size: 8pt; }
QLabel#Source { color: #526d8b; font-size: 7pt; }
QLabel#MiscHint { color: #4d80ad; font-size: 7pt; font-weight: 700; letter-spacing: 1px; }
QCheckBox { spacing: 7px; color: #80a0c2; font-size: 8pt; }
QCheckBox::indicator { width: 34px; height: 18px; border-radius: 9px; background: #2a3a4e; }
QCheckBox::indicator:checked { background: #1686f8; }
QScrollArea { border: 0; background: transparent; }
QLabel#Warning { background: #17263a; border: 1px solid #2a4665; border-radius: 7px; padding: 10px; color: #9eb8d7; font-size: 8pt; }
QPushButton#Arrow { border: 0; background: transparent; color: #6683a5; font-size: 11pt; font-weight: 700; padding: 0; }
QPushButton#Arrow:hover { color: #3295ff; }
QPushButton#SubArrow { border: 0; background: transparent; color: #567698; font-size: 9pt; font-weight: 700; padding: 0; }
QPushButton#SubArrow:hover { color: #3295ff; }
QLabel#SubBullet { color: #3b526c; }
QWidget#OptionsHost { background: #0c1826; border-top: 1px solid #1c2e44; border-bottom-left-radius: 9px; border-bottom-right-radius: 9px; }
QFrame#SubCard { background: transparent; border-radius: 6px; }
QFrame#SubCard:hover { background: #122234; }
QLabel#SubName { color: #d7e6fa; font-weight: 600; font-size: 9pt; }
QLabel#SubDescription { color: #76889f; font-size: 7pt; }
QPushButton#ThemeChoice { text-align: left; background: #111f31; border: 1px solid #29415e; border-radius: 9px; padding: 14px; color: #cbd9e8; font-weight: 600; }
QPushButton#ThemeChoice:hover { border: 1px solid #3295ff; }
QPushButton#ThemeChoice[selected="true"] { background: #123b68; border: 1px solid #3295ff; color: white; }
QLabel#Status { color: #3295ff; font-size: 8pt; font-weight: 700; }
)";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_sidebar(nullptr), m_content(nullptr),
      m_cardsLayout(nullptr), m_search(nullptr), m_title(nullptr), m_count(nullptr)
{
    setWindowTitle("Aorus");
    resize(1180, 760);
    setMinimumSize(900, 600);
    QSettings settings;
    m_theme = settings.value("menu/theme", "Cherry").toString();
    if (!QStringList({"Cherry", "Green", "Yellow", "Grey"}).contains(m_theme))
        m_theme = "Cherry";
    applyTheme(m_theme);

    m_tabs << "Visual" << "Player" << "Creator" << "Bypass"
           << "Macros" << "Level" << "Global" << "Recorder" << "Shortcuts" << "Menu Misc";

    QWidget *central = new QWidget(this);
    QHBoxLayout *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    buildSidebar();
    root->addWidget(m_sidebar);

    m_content = new QWidget;
    QVBoxLayout *main = new QVBoxLayout(m_content);
    main->setContentsMargins(0, 0, 0, 0);
    main->setSpacing(0);

    QFrame *header = new QFrame;
    header->setObjectName("Header");
    QHBoxLayout *head = new QHBoxLayout(header);
    head->setContentsMargins(26, 16, 26, 16);

    QVBoxLayout *titles = new QVBoxLayout;
    m_title = new QLabel("Visual");
    m_title->setObjectName("Title");
    QLabel *subtitle = new QLabel("Feature catalog based on the supplied Eclipse Menu source.");
    subtitle->setObjectName("Muted");
    titles->addWidget(m_title);
    titles->addWidget(subtitle);
    head->addLayout(titles);
    head->addStretch();

    m_search = new QLineEdit;
    m_search->setObjectName("Search");
    m_search->setPlaceholderText("Search features...");
    m_search->setClearButtonEnabled(true);
    head->addWidget(m_search);
    main->addWidget(header);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    QWidget *container = new QWidget;
    QVBoxLayout *outer = new QVBoxLayout(container);
    outer->setContentsMargins(25, 22, 25, 22);
    outer->setSpacing(15);

    QLabel *notice = new QLabel("CATALOG MODE  •  Toggles save local UI preferences only. They do not activate Eclipse functionality or modify Geometry Dash.");
    notice->setObjectName("Warning");
    notice->setWordWrap(true);
    outer->addWidget(notice);

    m_count = new QLabel;
    m_count->setObjectName("Muted");
    outer->addWidget(m_count);

    QWidget *cardsHost = new QWidget;
    m_cardsLayout = new QVBoxLayout(cardsHost);
    m_cardsLayout->setContentsMargins(0, 0, 0, 0);
    m_cardsLayout->setSpacing(10);
    outer->addWidget(cardsHost);
    outer->addStretch();

    scroll->setWidget(container);
    main->addWidget(scroll, 1);
    root->addWidget(m_content, 1);

    setCentralWidget(central);
    connect(m_search, &QLineEdit::textChanged, this, [this](const QString &) { rebuildCards(); });
    showTab("Visual");
}

void MainWindow::buildSidebar()
{
    QFrame *side = new QFrame;
    side->setObjectName("Sidebar");
    side->setFixedWidth(220);
    QVBoxLayout *layout = new QVBoxLayout(side);
    layout->setContentsMargins(17, 25, 17, 18);
    layout->setSpacing(7);

    QLabel *brand = new QLabel("AORUS");
    brand->setObjectName("Brand");
    QLabel *sub = new QLabel("GEOMETRY DASH");
    sub->setObjectName("SubBrand");
    layout->addWidget(brand);
    layout->addWidget(sub);
    layout->addSpacing(28);

    QLabel *section = new QLabel("CATEGORIES");
    section->setObjectName("Section");
    layout->addWidget(section);
    layout->addSpacing(6);

    const QStringList symbols = {"◈", "◉", "▦", "◇", "▶", "▤", "⚙", "●", "⌘", "✦"};
    for (int i = 0; i < m_tabs.size(); ++i) {
        QPushButton *button = new QPushButton(symbols.value(i) + "    " + m_tabs[i]);
        button->setObjectName("Nav");
        button->setProperty("active", false);
        button->setProperty("tab", m_tabs[i]);
        button->setCursor(Qt::PointingHandCursor);
        layout->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, tab = m_tabs[i]]() {
            showTab(tab);
        });
    }
    layout->addStretch();

    QLabel *status = new QLabel("●  CATALOG READY");
    status->setObjectName("Status");
    layout->addWidget(status);
    QLabel *version = new QLabel("AORUS  •  BUILD 0.3.0");
    version->setObjectName("Muted");
    layout->addWidget(version);

    m_sidebar = side;
}

void MainWindow::showTab(const QString &tab)
{
    m_currentTab = tab;
    m_title->setText(tab);
    m_search->setPlaceholderText(tab == "Menu Misc" ? "Search menu settings..." : "Search features...");
    const QList<QPushButton *> buttons = m_sidebar->findChildren<QPushButton *>();
    for (QPushButton *button : buttons) {
        bool active = button->property("tab").toString() == tab;
        button->setProperty("active", active);
        button->style()->unpolish(button);
        button->style()->polish(button);
    }
    m_search->clear();
    rebuildCards();
}

QCheckBox *MainWindow::makeToggle(const QString &settingsKey)
{
    AnimatedToggle *toggle = new AnimatedToggle(themeAccent(m_theme));
    toggle->setCursor(Qt::PointingHandCursor);
    toggle->setToolTip("Saves a local preference only; no game feature is connected.");
    QSettings settings;
    const QString key = "catalog/" + settingsKey;
    toggle->setInitialChecked(settings.value(key, false).toBool());
    connect(toggle, &QCheckBox::toggled, this, [key](bool checked) {
        QSettings settings;
        settings.setValue(key, checked);
    });
    return toggle;
}

bool MainWindow::optionMatches(const FeatureOption &option, const QString &query)
{
    if (query.isEmpty()) return true;
    if (option.name.contains(query, Qt::CaseInsensitive) ||
        option.description.contains(query, Qt::CaseInsensitive))
        return true;
    for (const FeatureOption &child : option.options)
        if (optionMatches(child, query)) return true;
    return false;
}

bool MainWindow::featureMatches(const FeatureInfo &feature, const QString &query)
{
    if (query.isEmpty()) return true;
    const QString haystack = feature.name + " " + feature.description + " " +
                             feature.sourceCategory + " " + feature.sourceFile;
    if (haystack.contains(query, Qt::CaseInsensitive)) return true;
    for (const FeatureOption &option : feature.options)
        if (optionMatches(option, query)) return true;
    return false;
}

QWidget *MainWindow::makeOptionRow(const FeatureOption &option, const QString &parentKey, int depth, bool forceExpand)
{
    QFrame *row = new QFrame;
    row->setObjectName("SubCard");
    QVBoxLayout *outer = new QVBoxLayout(row);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    const QString expandKey = parentKey + "::" + option.name;
    const bool hasChildren = !option.options.isEmpty();
    const bool isExpanded = hasChildren && (forceExpand || m_expanded.contains(expandKey));

    QWidget *header = new QWidget;
    QHBoxLayout *line = new QHBoxLayout(header);
    line->setContentsMargins(15 + depth * 20, 8, 15, 8);
    line->setSpacing(8);

    if (hasChildren) {
        QPushButton *arrow = new QPushButton(isExpanded ? QString("▾") : QString("▸"));
        arrow->setObjectName("SubArrow");
        arrow->setCursor(Qt::PointingHandCursor);
        arrow->setFixedWidth(18);
        connect(arrow, &QPushButton::clicked, this, [this, expandKey]() {
            if (m_expanded.contains(expandKey)) m_expanded.remove(expandKey);
            else m_expanded.insert(expandKey);
            rebuildCards();
        });
        line->addWidget(arrow);
    } else {
        QLabel *bullet = new QLabel("–");
        bullet->setObjectName("SubBullet");
        bullet->setFixedWidth(18);
        line->addWidget(bullet);
    }

    QVBoxLayout *texts = new QVBoxLayout;
    texts->setSpacing(1);
    QLabel *name = new QLabel(option.name);
    name->setObjectName("SubName");
    texts->addWidget(name);
    if (!option.description.isEmpty()) {
        QLabel *desc = new QLabel(option.description);
        desc->setObjectName("SubDescription");
        desc->setWordWrap(true);
        texts->addWidget(desc);
    }
    line->addLayout(texts, 1);
    line->addWidget(makeToggle(parentKey + "/" + option.name), 0, Qt::AlignVCenter);

    outer->addWidget(header);

    if (hasChildren && isExpanded) {
        QWidget *childHost = new QWidget;
        QVBoxLayout *childLayout = new QVBoxLayout(childHost);
        childLayout->setContentsMargins(0, 0, 0, 4);
        childLayout->setSpacing(2);
        for (const FeatureOption &child : option.options)
            childLayout->addWidget(makeOptionRow(child, expandKey, depth + 1, forceExpand));
        outer->addWidget(childHost);
    }

    return row;
}

QWidget *MainWindow::makeFeatureCard(const FeatureInfo &feature, bool forceExpand)
{
    QFrame *card = new QFrame;
    card->setObjectName("Card");
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(0, 0, 0, 0);
    cardLayout->setSpacing(0);

    const QString expandKey = feature.tab + "::" + feature.name + "::" + feature.sourceFile;
    const bool hasOptions = !feature.options.isEmpty();
    const bool isExpanded = hasOptions && (forceExpand || m_expanded.contains(expandKey));

    QWidget *header = new QWidget;
    QHBoxLayout *row = new QHBoxLayout(header);
    row->setContentsMargins(15, 12, 15, 12);
    row->setSpacing(10);

    if (hasOptions) {
        QPushButton *arrow = new QPushButton(isExpanded ? QString("▾") : QString("▸"));
        arrow->setObjectName("Arrow");
        arrow->setCursor(Qt::PointingHandCursor);
        arrow->setFixedWidth(22);
        connect(arrow, &QPushButton::clicked, this, [this, expandKey]() {
            if (m_expanded.contains(expandKey)) m_expanded.remove(expandKey);
            else m_expanded.insert(expandKey);
            rebuildCards();
        });
        row->addWidget(arrow, 0, Qt::AlignTop);
    } else {
        QLabel *spacer = new QLabel;
        spacer->setFixedWidth(22);
        row->addWidget(spacer);
    }

    QVBoxLayout *texts = new QVBoxLayout;
    texts->setSpacing(2);
    QLabel *title = new QLabel(feature.name);
    title->setObjectName("FeatureName");
    QLabel *desc = new QLabel(feature.description);
    desc->setObjectName("Description");
    desc->setWordWrap(true);
    QLabel *source = new QLabel("SOURCE: " + feature.sourceCategory + " / " + feature.sourceFile);
    source->setObjectName("Source");
    texts->addWidget(title);
    texts->addWidget(desc);
    texts->addWidget(source);
    if (hasOptions) {
        const int n = feature.options.size();
        QLabel *miscHint = new QLabel(QString("%1 MISC OPTION%2").arg(n).arg(n == 1 ? "" : "S"));
        miscHint->setObjectName("MiscHint");
        texts->addWidget(miscHint);
    }
    row->addLayout(texts, 1);
    row->addWidget(makeToggle(feature.tab + "/" + feature.name), 0, Qt::AlignVCenter);

    cardLayout->addWidget(header);

    if (hasOptions && isExpanded) {
        QWidget *optionsHost = new QWidget;
        optionsHost->setObjectName("OptionsHost");
        QVBoxLayout *optLayout = new QVBoxLayout(optionsHost);
        optLayout->setContentsMargins(0, 6, 0, 10);
        optLayout->setSpacing(2);
        for (const FeatureOption &opt : feature.options)
            optLayout->addWidget(makeOptionRow(opt, expandKey, 1, forceExpand));
        cardLayout->addWidget(optionsHost);
    }

    return card;
}

void MainWindow::rebuildCards()
{
    while (QLayoutItem *item = m_cardsLayout->takeAt(0)) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    const QString query = m_search->text().trimmed();
    if (m_currentTab == "Menu Misc") {
        buildThemeSettings(query);
        return;
    }
    const QVector<FeatureInfo> all = featureCatalog();
    int shown = 0;
    for (const FeatureInfo &feature : all) {
        if (feature.tab != m_currentTab) continue;
        if (!featureMatches(feature, query)) continue;

        // While searching, auto-expand any card whose match lives inside its misc options
        // (so e.g. searching "tint" opens Noclip and shows the tint sub-options directly).
        const bool forceExpand = !query.isEmpty();
        m_cardsLayout->addWidget(makeFeatureCard(feature, forceExpand));
        ++shown;
    }
    if (shown == 0) {
        QLabel *empty = new QLabel("No features match this search.");
        empty->setObjectName("Muted");
        m_cardsLayout->addWidget(empty);
    }
    m_count->setText(QString("%1 feature entries").arg(shown));
}

void MainWindow::applyTheme(const QString &theme)
{
    m_theme = theme;
    const QColor accent = themeAccent(theme);
    QString style = QString::fromUtf8(STYLE);
    // Keep the dark surfaces neutral while adapting all interactive accents.
    style.replace("#3295ff", accent.name());
    style.replace("#1686f8", accent.name());
    style.replace("#32699d", accent.darker(145).name());
    style.replace("#123b68", accent.darker(350).name());
    style.replace("#4d80ad", accent.lighter(110).name());
    setStyleSheet(style);
}

void MainWindow::buildThemeSettings(const QString &query)
{
    const QStringList themes = {"Cherry", "Green", "Yellow", "Grey"};
    const bool showAll = query.isEmpty() || QString("menu color theme appearance").contains(query, Qt::CaseInsensitive);
    QFrame *card = new QFrame;
    card->setObjectName("Card");
    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(22, 20, 22, 22);
    layout->setSpacing(12);
    QLabel *title = new QLabel("Menu color");
    title->setObjectName("FeatureName");
    layout->addWidget(title);
    QLabel *description = new QLabel("Choose an accent for the menu. Your selection is saved automatically.");
    description->setObjectName("Description");
    description->setWordWrap(true);
    layout->addWidget(description);
    layout->addSpacing(4);
    int shown = 0;
    for (const QString &theme : themes) {
        if (!showAll && !theme.contains(query, Qt::CaseInsensitive)) continue;
        QPushButton *choice = new QPushButton(QString("%1    %2%3")
            .arg(QString::fromUtf8("●"), theme, theme == m_theme ? "   •   SELECTED" : ""));
        choice->setObjectName("ThemeChoice");
        choice->setProperty("selected", theme == m_theme);
        choice->setCursor(Qt::PointingHandCursor);
        choice->setToolTip("Use the " + theme + " menu color");
        layout->addWidget(choice);
        connect(choice, &QPushButton::clicked, this, [this, theme]() {
            QSettings().setValue("menu/theme", theme);
            applyTheme(theme);
            rebuildCards();
        });
        ++shown;
    }
    if (shown) {
        m_cardsLayout->addWidget(card);
    } else {
        delete card;
        QLabel *empty = new QLabel("No menu settings match this search.");
        empty->setObjectName("Muted");
        m_cardsLayout->addWidget(empty);
    }
    m_count->setText(QString("%1 color theme%2").arg(shown).arg(shown == 1 ? "" : "s"));
}
