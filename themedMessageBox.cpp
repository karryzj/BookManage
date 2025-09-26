#include "themeManager.h"
#include "themedMessageBox.h"

ThemedMessageBox::ThemedMessageBox(QWidget* parent)
    : QMessageBox(parent)
{
    ThemeManager::instance().applyToNewWindow(this);
}

ThemedMessageBox::ThemedMessageBox(Icon icon, const QString& title, const QString& text,
                                   StandardButtons buttons, QWidget* parent)
    : QMessageBox(icon, title, text, buttons, parent)
{
    ThemeManager::instance().applyToNewWindow(this);
}

void ThemedMessageBox::showEvent(QShowEvent* event)
{
    QMessageBox::showEvent(event);
    ThemeManager::instance().applyToNewWindow(this);
}

int ThemedMessageBox::information(QWidget* parent, const QString& title, const QString& text,
                                  StandardButtons buttons)
{
    ThemedMessageBox msgBox(Information, title, text, buttons, parent);
    return msgBox.exec();
}

int ThemedMessageBox::warning(QWidget* parent, const QString& title, const QString& text,
                              StandardButtons buttons)
{
    ThemedMessageBox msgBox(Warning, title, text, buttons, parent);
    return msgBox.exec();
}

int ThemedMessageBox::question(QWidget* parent, const QString& title, const QString& text,
                               StandardButtons buttons)
{
    ThemedMessageBox msgBox(Question, title, text, buttons, parent);
    return msgBox.exec();
}

int ThemedMessageBox::critical(QWidget* parent, const QString& title, const QString& text,
                               StandardButtons buttons)
{
    ThemedMessageBox msgBox(Critical, title, text, buttons, parent);
    return msgBox.exec();
}
