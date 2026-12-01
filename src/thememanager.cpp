#include "thememanager.h"

#include <QApplication>
#include <QFontDatabase>
#include <QPalette>
#include <QSettings>

ThemeManager& ThemeManager::instance()
{
    static ThemeManager instance;
    return instance;
}

ThemeManager::ThemeManager()
    : currentThemeName("Dark")
{
    initializeThemes();

    QSettings settings("Simpler", "Simpler");
    const QString savedTheme = settings.value("theme").toString();
    const QString savedFont = settings.value("monospaceFont").toString();
    if (themes.contains(savedTheme))
        currentThemeName = savedTheme;
    if (!savedFont.isEmpty() && availableMonospaceFonts().contains(savedFont))
        monospaceFontName = savedFont;
    if (!availableMonospaceFonts().contains(monospaceFontName)) {
        const QStringList fonts = availableMonospaceFonts();
        if (!fonts.isEmpty())
            monospaceFontName = fonts.first();
    }

    applyTheme(currentTheme());
}

void ThemeManager::initializeThemes()
{
    EditorTheme dark;
    dark.name = "Dark";
    dark.variant = "dark";
    dark.background = QColor("#181a1c");
    dark.foreground = QColor("#dfe1e5");
    dark.cursor = QColor("#dfe1e5");
    dark.selection = QColor("#375a82");
    dark.lineHighlight = QColor("#2a2b2e");
    dark.lineNumber = QColor("#85888e");
    dark.lineNumberBg = QColor("#181a1c");
    dark.keyword = QColor("#cf8e6d");
    dark.function = QColor("#56a8f5");
    dark.string = QColor("#6aab73");
    dark.number = QColor("#2aacb8");
    dark.comment = QColor("#8b8e94");
    dark.operator_ = QColor("#dfe1e5");

    EditorTheme light;
    light.name = "Light";
    light.variant = "light";
    light.background = QColor("#ffffff");
    light.foreground = QColor("#202124");
    light.cursor = QColor("#202124");
    light.selection = QColor("#c7ddf8");
    light.lineHighlight = QColor("#f2f4f7");
    light.lineNumber = QColor("#6c7078");
    light.lineNumberBg = QColor("#f7f8fa");
    light.keyword = QColor("#9e4a22");
    light.function = QColor("#1750a3");
    light.string = QColor("#067d17");
    light.number = QColor("#1750a3");
    light.comment = QColor("#6c7078");
    light.operator_ = QColor("#202124");

    const char *darkAnsi[] = {
        "#1e1f22", "#f75464", "#6aab73", "#c5a05a",
        "#6c9ef8", "#c77dbb", "#4db5bd", "#dfe1e5",
        "#85888e", "#ff7383", "#8ccb95", "#e4c078",
        "#8fb6ff", "#e2a2d9", "#75d3da", "#ffffff"
    };
    const char *lightAnsi[] = {
        "#202124", "#b22b3a", "#067d17", "#8c6200",
        "#1750a3", "#8e398e", "#006e75", "#575b62",
        "#6c7078", "#c42b3b", "#168328", "#986f00",
        "#2365bc", "#a345a3", "#007f87", "#202124"
    };
    auto setAnsi = [](EditorTheme &theme, const char *const *colors) {
        QColor *colorFields[] = {
            &theme.color_01, &theme.color_02, &theme.color_03, &theme.color_04,
            &theme.color_05, &theme.color_06, &theme.color_07, &theme.color_08,
            &theme.color_09, &theme.color_10, &theme.color_11, &theme.color_12,
            &theme.color_13, &theme.color_14, &theme.color_15, &theme.color_16
        };
        for (int i = 0; i < 16; ++i)
            *colorFields[i] = QColor(colors[i]);
    };
    setAnsi(dark, darkAnsi);
    setAnsi(light, lightAnsi);
    themes.insert(dark.name, dark);
    themes.insert(light.name, light);
}

QStringList ThemeManager::availableThemes() const
{
    return themes.keys();
}

QStringList ThemeManager::availableMonospaceFonts() const
{
    QStringList fonts;
    for (const QString &family : QFontDatabase::families()) {
        if (QFontDatabase::isFixedPitch(family))
            fonts.append(family);
    }
    fonts.sort(Qt::CaseInsensitive);
    return fonts;
}

QString ThemeManager::monospaceFont() const
{
    return monospaceFontName;
}

void ThemeManager::setMonospaceFont(const QString &family)
{
    if (!availableMonospaceFonts().contains(family))
        return;
    monospaceFontName = family;
    QSettings("Simpler", "Simpler").setValue("monospaceFont", family);
}

EditorTheme ThemeManager::getTheme(const QString &name) const
{
    return themes.value(name, themes.value("Dark"));
}

EditorTheme ThemeManager::currentTheme() const
{
    return getTheme(currentThemeName);
}

void ThemeManager::setCurrentTheme(const QString &name)
{
    if (!themes.contains(name))
        return;
    currentThemeName = name;
    applyTheme(currentTheme());
    QSettings("Simpler", "Simpler").setValue("theme", name);
}

QString ThemeManager::toStyleSheet(const EditorTheme &theme) const
{
    QString font = monospaceFontName;
    font.replace('\'', "\\'");
    const bool dark = theme.variant == "dark";
    const QString chrome = dark ? "#26282c" : "#f2f3f5";
    const QString border = dark ? "#393b40" : "#d3d5d9";
    const QString accent = dark ? "#4c8ed9" : "#3574c7";

    return QString(
        "QMainWindow, QWidget { background-color: %7; color: %2; }"
        "TerminalWidget, QPlainTextEdit, QTextEdit { background-color: %1; color: %2; }"
        "QPlainTextEdit, QTextEdit { selection-background-color: %3; font-family: '%6', monospace; }"
        "QMenuBar, QToolBar, QStatusBar { background-color: %7; color: %2; }"
        "QMenuBar, QToolBar { border-bottom: 1px solid %8; }"
        "QStatusBar { border-top: 1px solid %8; }"
        "QMenuBar::item { padding: 4px 8px; }"
        "QMenuBar::item:selected, QMenu::item:selected { background-color: %3; }"
        "QMenu { background-color: %7; color: %2; border: 1px solid %8; }"
        "QMenu::item { padding: 5px 24px; }"
        "QDockWidget { background-color: %7; color: %2; }"
        "QDockWidget::title { background-color: %7; padding: 5px; }"
        "QTabWidget::pane { border: 1px solid %8; border-radius: 6px;"
        " padding: 4px; background-color: %1; }"
        "QTabWidget::tab-bar { left: 0px; }"
        "QTabBar { background-color: %7; border: none; }"
        "QTabBar::tab { background-color: %7; color: %4; padding: 6px 12px;"
        " border: none; border-bottom: 2px solid transparent;"
        " border-top-left-radius: 5px; border-top-right-radius: 5px; }"
        "QTabBar::tab:hover { background-color: %5; color: %2; }"
        "QTabBar::tab:selected { background-color: %1; color: %2; border-bottom: 2px solid %9; }"
        "QSplitter::handle { background-color: %8; }"
        "QSplitter::handle:horizontal { width: 3px; }"
        "QSplitter::handle:vertical { height: 3px; }"
        "QSplitter::handle:hover, QSplitter::handle:pressed { background-color: %9; }"
        "QFrame, QAbstractScrollArea { border: none; }"
        "QScrollBar:vertical { background: %7; width: 10px; }"
        "QScrollBar::handle:vertical { background: %4; min-height: 24px; border-radius: 5px; }"
        "QScrollBar:horizontal { background: %7; height: 10px; }"
        "QScrollBar::handle:horizontal { background: %4; min-width: 24px; border-radius: 5px; }"
        "QScrollBar::add-page, QScrollBar::sub-page { background: %7; }"
        "QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }"
        "QPushButton { background-color: %7; color: %2; border: 1px solid %8;"
        " border-radius: 4px; padding: 5px 10px; }"
        "QPushButton:hover, QToolButton:hover { background-color: %5; }"
        "QToolButton { background-color: transparent; color: %2; border: none; padding: 4px; }"
        "QLineEdit, QComboBox { background-color: %1; color: %2; border: 1px solid %8;"
        " border-radius: 4px; padding: 4px; }"
        "QLineEdit:focus, QComboBox:focus { border: 1px solid %9; }"
        "QListWidget, QTreeView, QTableView { background-color: %1; color: %2;"
        " alternate-background-color: %5; selection-background-color: %3; border: none; }"
        "QHeaderView::section { background-color: %7; color: %2; padding: 4px;"
        " border: none; border-right: 1px solid %8; border-bottom: 1px solid %8; }"
    ).arg(theme.background.name(), theme.foreground.name(), theme.selection.name(),
          theme.lineNumber.name(), theme.lineHighlight.name(), font, chrome, border, accent);
}

void ThemeManager::applyTheme(const EditorTheme &theme) const
{
    qApp->setStyleSheet(toStyleSheet(theme));

    QPalette pal;
    pal.setColor(QPalette::Window, theme.variant == "dark" ? QColor("#26282c") : QColor("#f2f3f5"));
    pal.setColor(QPalette::WindowText, theme.foreground);
    pal.setColor(QPalette::Base, theme.background);
    pal.setColor(QPalette::Text, theme.foreground);
    pal.setColor(QPalette::Button, theme.lineHighlight);
    pal.setColor(QPalette::ButtonText, theme.foreground);
    pal.setColor(QPalette::Highlight, theme.selection);
    pal.setColor(QPalette::HighlightedText, theme.foreground);
    pal.setColor(QPalette::ToolTipBase, theme.lineHighlight);
    pal.setColor(QPalette::ToolTipText, theme.foreground);
    qApp->setPalette(pal);
}
