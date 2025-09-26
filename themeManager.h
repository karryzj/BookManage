#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QObject>
#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QStyleHints>
#include <QTimer>

class ThemeManager : public QObject
{
    Q_OBJECT
public:
    enum Theme
    {
        Light,
        Dark,
        System
    };
    static ThemeManager &instance();

    void setTheme(Theme theme);
    void applySystemTheme();
    void applyToNewWindow(QWidget* window);
    void setWindowDarkTitleBar(QWidget* window, bool dark);
    Theme currentTheme() const
    {
        return m_currentTheme;
    }
signals:
    void themeChanged(Theme theme);

private:
    explicit ThemeManager(QObject *parent = nullptr);
    ~ThemeManager() = default;
    ThemeManager(const ThemeManager &) = delete;
    ThemeManager &operator=(const ThemeManager &) = delete;

    QString loadStyleSheet(const QString &path);
    void applyThemeStyle(Theme theme);
    void setDarkTitleBar(bool dark);

private slots:
    void onSystemThemeChanged();

private:
    Theme m_currentTheme;
    bool m_isDarkMode = false;
    #if QT_VERSION < QT_VERSION_CHECK(6, 5, 0)
    QTimer *m_systemThemeTimer;
    Theme m_lastSystemTheme;

    Theme getCurrentSystemTheme();
    void checkSystemThemeChange();
    #endif
};

#endif // THEMEMANAGER_H
