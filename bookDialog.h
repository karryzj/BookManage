#ifndef BOOKDIALOG_H
#define BOOKDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>

class BookDialog : public QDialog
{
    Q_OBJECT
public:
    BookDialog(QWidget *parent = nullptr);

    QString title() const;
    QString author() const;
    QString isbn() const;
    QString year() const;
    QString description() const;

    void setTitle(const QString &title);
    void setAuthor(const QString &author);
    void setIsbn(const QString &isbn);
    void setYear(const QString &year);
    void setDescription(const QString &description);

private slots:
    void validateInput();

private:
    void setupUi();

    QLineEdit *m_titleEdit;
    QLineEdit *m_authorEdit;
    QLineEdit *m_isbnEdit;
    QLineEdit *m_yearEdit;
    QTextEdit *m_descriptionEdit;
    QPushButton *m_okButton;
};

#endif // BOOKDIALOG_H
