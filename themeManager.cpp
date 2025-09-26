#include <QDebug>
#include <QStyle>
#include <QStyleFactory>
#include <QPalette>
#include <QWidget>
#ifdef Q_OS_WIN
    #include <Windows.h>
    #include <dwmapi.h>
    #include <QWindow>
    #include <QSettings>
#endif
#include "themeManager.h"

ThemeManager &ThemeManager::instance()
{
    static ThemeManager instance;
    return instance;
}

void ThemeManager::setTheme(Theme theme)
{
    if (m_currentTheme == theme)
    {
        return;
    }

    m_currentTheme = theme;

    if (theme == System)
    {
        applySystemTheme();
    }
    else
    {
        applyThemeStyle(theme);
    }

    emit themeChanged(theme);
}

void ThemeManager::applySystemTheme()
{
    Theme systemTheme = Light;

    // Qt 6+ 支持
    #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    if (qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark)
    {
        systemTheme = Dark;
    }
    #else
    #ifdef Q_OS_WIN
    // Windows 注册表检测
    QSettings settings("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                       QSettings::NativeFormat);
    bool appsUseLightTheme = settings.value("AppsUseLightTheme", true).toBool();
    if (!appsUseLightTheme)
    {
        systemTheme = Dark;
    }
    #elif defined(Q_OS_MACOS)
    // macOS 检测 (通过系统命令)
    QProcess process;
    process.start("defaults", QStringList() << "read" << "-g" << "AppleInterfaceStyle");
    process.waitForFinished();
    QString result = process.readAllStandardOutput().trimmed();
    if (result == "Dark")
    {
        systemTheme = Dark;
    }
    #else
    // Linux 等其他平台
    QString desktopSession = qgetenv("DESKTOP_SESSION");
    QString gtkTheme = qgetenv("GTK_THEME");
    QString qtQpaTheme = qgetenv("QT_QPA_PLATFORMTHEME");

    if (gtkTheme.contains("dark", Qt::CaseInsensitive) ||
            desktopSession.contains("dark", Qt::CaseInsensitive) ||
            qtQpaTheme.contains("dark", Qt::CaseInsensitive))
    {
        systemTheme = Dark;
    }
    #endif
    #endif

    applyThemeStyle(systemTheme);
    qDebug() << "Applied system theme:" << (systemTheme == Dark ? "Dark" : "Light");
}

void ThemeManager::applyToNewWindow(QWidget *window)
{
    if (window && window->isWindow())
    {
        // 确保窗口已经有了原生句柄
        if (!window->windowHandle())
        {
            window->setAttribute(Qt::WA_NativeWindow, true);
            window->winId(); // 强制创建原生窗口
        }

        #ifdef Q_OS_WIN
        // 为新窗口应用当前的暗色模式设置
        setWindowDarkTitleBar(window, m_isDarkMode);
        #endif
    }
}

void ThemeManager::setWindowDarkTitleBar(QWidget *window, bool dark)
{
    #ifdef Q_OS_WIN
    if (window && window->isWindow() && window->windowHandle())
    {
        HWND hwnd = reinterpret_cast<HWND>(window->windowHandle()->winId());
        BOOL value = dark ? TRUE : FALSE;
        HRESULT hr = E_FAIL;

        hr = DwmSetWindowAttribute(hwnd, 20, &value, sizeof(value));
        if (FAILED(hr))
        {
            hr = DwmSetWindowAttribute(hwnd, 19, &value, sizeof(value));
        }
    }
    #else
    Q_UNUSED(window)
    Q_UNUSED(dark)
    #endif
}

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent), m_currentTheme(Light), m_isDarkMode(false)
{
    // 设置 Fusion 样式作为基础
    QApplication::setStyle(QStyleFactory::create("Fusion"));

    // 监听系统主题变化
    #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    if (auto *hints = qApp->styleHints())
    {
        connect(hints, &QStyleHints::colorSchemeChanged,
                this, &ThemeManager::onSystemThemeChanged);
    }
    #else
    // 创建定时器定期检查系统主题变化
    m_systemThemeTimer = new QTimer(this);
    connect(m_systemThemeTimer, &QTimer::timeout, this, &ThemeManager::checkSystemThemeChange);
    m_systemThemeTimer->start(2000); // 每2秒检查一次

    // 记录当前系统主题状态
    m_lastSystemTheme = getCurrentSystemTheme();
    #endif

    // 初始应用系统主题
    applySystemTheme();
}

QString ThemeManager::loadStyleSheet(const QString &path)
{
    QFile file(path);
    if (!file.open(QFile::ReadOnly | QFile::Text))
    {
        qWarning() << "Could not open stylesheet file:" << path;
        return "";
    }
    QTextStream in(&file);
    return in.readAll();
}

void ThemeManager::applyThemeStyle(Theme theme)
{
    QString styleSheet;
    QPalette palette;

    if (theme == Dark)
    {
        styleSheet = loadStyleSheet(":/resources/styles/dark.qss");

        // 设置深色调色板
        palette.setColor(QPalette::Window, QColor(53, 53, 53));
        palette.setColor(QPalette::WindowText, QColor(255, 255, 255));
        palette.setColor(QPalette::Base, QColor(25, 25, 25));
        palette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
        palette.setColor(QPalette::ToolTipBase, QColor(0, 0, 0));
        palette.setColor(QPalette::ToolTipText, QColor(255, 255, 255));
        palette.setColor(QPalette::Text, QColor(255, 255, 255));
        palette.setColor(QPalette::Button, QColor(53, 53, 53));
        palette.setColor(QPalette::ButtonText, QColor(255, 255, 255));
        palette.setColor(QPalette::BrightText, QColor(255, 0, 0));
        palette.setColor(QPalette::Link, QColor(42, 130, 218));
        palette.setColor(QPalette::Highlight, QColor(42, 130, 218));
        palette.setColor(QPalette::HighlightedText, QColor(0, 0, 0));
        m_isDarkMode = true;
        // 设置暗色标题栏
        setDarkTitleBar(true);
    }
    else
    {
        styleSheet = loadStyleSheet(":/resources/styles/light.qss");

        // 使用默认浅色调色板
        palette = qApp->style()->standardPalette();
        m_isDarkMode = false;
        // 设置浅色标题栏
        setDarkTitleBar(false);
    }

    qApp->setPalette(palette);
    qApp->setStyleSheet(styleSheet);

    // 延迟设置标题栏，避免被Qt刷新覆盖
    QTimer::singleShot(0, [this]()
    {
        setDarkTitleBar(m_isDarkMode);
    });
}

void ThemeManager::setDarkTitleBar(bool dark)
{
    #ifdef Q_OS_WIN
    // 获取所有顶级窗口
    QWidgetList topLevelWidgets = QApplication::topLevelWidgets();

    for (QWidget * widget : topLevelWidgets)
    {
        if (widget->isWindow() && widget->windowHandle())
        {
            setWindowDarkTitleBar(widget, dark);
        }
    }
    m_isDarkMode = dark;
    #else
    Q_UNUSED(dark)
    // 非 Windows 平台暂不支持
    qDebug() << "Dark title bar is only supported on Windows platform";
    #endif
}

void ThemeManager::onSystemThemeChanged()
{
    if (m_currentTheme == System)
    {
        applySystemTheme();
    }
}

#if QT_VERSION < QT_VERSION_CHECK(6, 5, 0)
ThemeManager::Theme ThemeManager::getCurrentSystemTheme()
{
    Theme systemTheme = Light;

    #ifdef Q_OS_WIN
    QSettings settings("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                       QSettings::NativeFormat);
    bool appsUseLightTheme = settings.value("AppsUseLightTheme", true).toBool();
    if (!appsUseLightTheme)
    {
        systemTheme = Dark;
    }
    #elif defined(Q_OS_MACOS)
    QProcess process;
    process.start("defaults", QStringList() << "read" << "-g" << "AppleInterfaceStyle");
    process.waitForFinished();
    QString result = process.readAllStandardOutput().trimmed();
    if (result == "Dark")
    {
        systemTheme = Dark;
    }
    #else
    QString desktopSession = qgetenv("DESKTOP_SESSION");
    QString gtkTheme = qgetenv("GTK_THEME");
    QString qtQpaTheme = qgetenv("QT_QPA_PLATFORMTHEME");

    if (gtkTheme.contains("dark", Qt::CaseInsensitive) ||
            desktopSession.contains("dark", Qt::CaseInsensitive) ||
            qtQpaTheme.contains("dark", Qt::CaseInsensitive))
    {
        systemTheme = Dark;
    }
    #endif

    return systemTheme;
}

void ThemeManager::checkSystemThemeChange()
{
    if (m_currentTheme != System)
    {
        return; // 只在系统主题模式下检查
    }

    Theme currentSystemTheme = getCurrentSystemTheme();
    if (currentSystemTheme != m_lastSystemTheme)
    {
        m_lastSystemTheme = currentSystemTheme;
        applySystemTheme();
        qDebug() << "System theme changed, applied new theme:" << (currentSystemTheme == Dark ? "Dark" : "Light");
    }
}
#endif
