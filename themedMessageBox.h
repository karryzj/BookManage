#ifndef THEMEDMESSAGEBOX_H
#define THEMEDMESSAGEBOX_H

#include <QMessageBox>

class ThemedMessageBox : public QMessageBox
{
    Q_OBJECT
public:
    explicit ThemedMessageBox(QWidget* parent = nullptr);
    ThemedMessageBox(Icon icon, const QString& title, const QString& text,
                     StandardButtons buttons = NoButton, QWidget* parent = nullptr);

    static int information(QWidget* parent, const QString& title, const QString& text,
                           StandardButtons buttons = Ok);
    static int warning(QWidget* parent, const QString& title, const QString& text,
                       StandardButtons buttons = Ok);
    static int question(QWidget* parent, const QString& title, const QString& text,
                        StandardButtons buttons = Yes | No);
    static int critical(QWidget* parent, const QString& title, const QString& text,
                        StandardButtons buttons = Ok);

protected:
    void showEvent(QShowEvent* event) override;
};

#endif // THEMEDMESSAGEBOX_H
