#ifndef THEMEDDIALOG_H
#define THEMEDDIALOG_H

#include <QDialog>
#include "themeManager.h"

class ThemedDialog : public QDialog
{
public:
    explicit ThemedDialog(QWidget* parent = nullptr) : QDialog(parent)
    {
        // 在构造函数中应用主题
        ThemeManager::instance().applyToNewWindow(this);
    }

protected:
    void showEvent(QShowEvent* event) override
    {
        QDialog::showEvent(event);
        // 在显示时再次确保应用了正确的标题栏样式
        ThemeManager::instance().applyToNewWindow(this);
    }
};

#endif // THEMEDDIALOG_H
