#include "bookDialog.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QGroupBox>
#include <QRegularExpressionValidator>

BookDialog::BookDialog(QWidget *parent) : QDialog(parent)
{
    setupUi();
    validateInput();
}

void BookDialog::setupUi()
{
    setWindowTitle("图书信息");
    setMinimumSize(400, 300);
    resize(500, 400);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 基本信息组
    QGroupBox *basicGroup = new QGroupBox("基本信息", this);
    QFormLayout *formLayout = new QFormLayout(basicGroup);

    m_titleEdit = new QLineEdit(this);
    m_titleEdit->setPlaceholderText("请输入图书标题");

    m_authorEdit = new QLineEdit(this);
    m_authorEdit->setPlaceholderText("请输入作者姓名");

    m_isbnEdit = new QLineEdit(this);
    m_isbnEdit->setPlaceholderText("例如: 978-0321714114");
    // ISBN 格式验证
    QRegularExpressionValidator *isbnValidator =
        new QRegularExpressionValidator(QRegularExpression("^[0-9-]{10,17}$"), this);
    m_isbnEdit->setValidator(isbnValidator);

    m_yearEdit = new QLineEdit(this);
    m_yearEdit->setPlaceholderText("例如: 2023");
    // 年份验证
    QRegularExpressionValidator *yearValidator =
        new QRegularExpressionValidator(QRegularExpression("^[12][0-9]{3}$"), this);
    m_yearEdit->setValidator(yearValidator);

    formLayout->addRow("书名*:", m_titleEdit);
    formLayout->addRow("作者*:", m_authorEdit);
    formLayout->addRow("ISBN:", m_isbnEdit);
    formLayout->addRow("出版年份:", m_yearEdit);

    // 描述信息组
    QGroupBox *descGroup = new QGroupBox("图书描述", this);
    QVBoxLayout *descLayout = new QVBoxLayout(descGroup);

    m_descriptionEdit = new QTextEdit(this);
    m_descriptionEdit->setPlaceholderText("请输入图书描述信息（可选）");
    m_descriptionEdit->setMaximumHeight(100);
    descLayout->addWidget(m_descriptionEdit);

    // 按钮
    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_okButton = buttonBox->button(QDialogButtonBox::Ok);
    m_okButton->setText("确定");
    buttonBox->button(QDialogButtonBox::Cancel)->setText("取消");

    mainLayout->addWidget(basicGroup);
    mainLayout->addWidget(descGroup);
    mainLayout->addWidget(buttonBox);

    // 连接信号
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    connect(m_titleEdit, &QLineEdit::textChanged, this, &BookDialog::validateInput);
    connect(m_authorEdit, &QLineEdit::textChanged, this, &BookDialog::validateInput);
}

void BookDialog::validateInput()
{
    bool valid = !m_titleEdit->text().trimmed().isEmpty() &&
                 !m_authorEdit->text().trimmed().isEmpty();
    m_okButton->setEnabled(valid);
}

QString BookDialog::title() const { return m_titleEdit->text().trimmed(); }
QString BookDialog::author() const { return m_authorEdit->text().trimmed(); }
QString BookDialog::isbn() const { return m_isbnEdit->text().trimmed(); }
QString BookDialog::year() const { return m_yearEdit->text().trimmed(); }
QString BookDialog::description() const { return m_descriptionEdit->toPlainText().trimmed(); }

void BookDialog::setTitle(const QString &title) { m_titleEdit->setText(title); }
void BookDialog::setAuthor(const QString &author) { m_authorEdit->setText(author); }
void BookDialog::setIsbn(const QString &isbn) { m_isbnEdit->setText(isbn); }
void BookDialog::setYear(const QString &year) { m_yearEdit->setText(year); }
void BookDialog::setDescription(const QString &description) { m_descriptionEdit->setPlainText(description); }
