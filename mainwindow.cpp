#include "mainWindow.h"
#include "bookDialog.h"
#include "thememanager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QSplitter>
#include <QGroupBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    setupModel();
    setupConnections();
    addSampleData();
    updateBookCount();

    // 监听主题变化
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
            this, &MainWindow::onThemeChanged);
}

MainWindow::~MainWindow() {}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    ThemeManager::instance().applyToNewWindow(this);
}

void MainWindow::setupUi()
{
    setWindowTitle("图书管理系统 - Fusion Style");
    setMinimumSize(1000, 700);
    resize(1200, 800);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // 搜索区域
    QGroupBox *searchGroup = new QGroupBox("搜索图书", this);
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);

    m_searchCombo = new QComboBox(this);
    m_searchCombo->addItems({"书名", "作者", "ISBN", "出版年份"});
    m_searchCombo->setMinimumWidth(100);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("输入搜索关键词...");
    m_searchEdit->setMinimumWidth(200);

    m_searchButton = new QPushButton("搜索", this);
    m_searchButton->setMinimumWidth(80);

    searchLayout->addWidget(new QLabel("搜索类型:"));
    searchLayout->addWidget(m_searchCombo);
    searchLayout->addWidget(new QLabel("关键词:"));
    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(m_searchButton);
    searchLayout->addStretch();

    // 操作按钮区域
    QGroupBox *buttonGroup = new QGroupBox("图书操作", this);
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonGroup);

    m_addButton = new QPushButton("添加图书", this);
    m_editButton = new QPushButton("编辑图书", this);
    m_deleteButton = new QPushButton("删除图书", this);

    // 设置按钮图标和样式
    m_addButton->setIcon(QIcon(":/resources/icons/add.png"));
    m_editButton->setIcon(QIcon(":/resources/icons/edit.png"));
    m_deleteButton->setIcon(QIcon(":/resources/icons/delete.png"));

    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    // 表格视图
    m_tableView = new QTableView(this);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSortingEnabled(true);
    m_tableView->horizontalHeader()->setStretchLastSection(true);

    // 使用分割器布局
    QSplitter *splitter = new QSplitter(Qt::Vertical, this);

    QWidget *topWidget = new QWidget();
    QVBoxLayout *topLayout = new QVBoxLayout(topWidget);
    topLayout->addWidget(searchGroup);
    topLayout->addWidget(buttonGroup);
    topLayout->setContentsMargins(0, 0, 0, 0);

    splitter->addWidget(topWidget);
    splitter->addWidget(m_tableView);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(splitter);

    createMenus();
    createToolBar();
    createStatusBar();
}

void MainWindow::setupModel()
{
    m_model = new QStandardItemModel(0, 4, this);
    m_model->setHorizontalHeaderLabels({"书名", "作者", "ISBN", "出版年份"});
    m_tableView->setModel(m_model);

    // 设置列宽
    m_tableView->setColumnWidth(0, 250);
    m_tableView->setColumnWidth(1, 150);
    m_tableView->setColumnWidth(2, 150);
    m_tableView->setColumnWidth(3, 100);
}

void MainWindow::setupConnections()
{
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddBook);
    connect(m_editButton, &QPushButton::clicked, this, &MainWindow::onEditBook);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteBook);
    connect(m_searchButton, &QPushButton::clicked, this, &MainWindow::onSearchBooks);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearchBooks);
}

void MainWindow::createMenus()
{
    QMenuBar *menuBar = this->menuBar();

    // 文件菜单
    QMenu *fileMenu = menuBar->addMenu("文件(&F)");
    fileMenu->addAction("新建数据库", [this]()
    {
        m_model->clear();
        m_model->setHorizontalHeaderLabels({"书名", "作者", "ISBN", "出版年份"});
        updateBookCount();
    });
    fileMenu->addSeparator();
    fileMenu->addAction("退出", this, &QWidget::close);

    // 编辑菜单
    QMenu *editMenu = menuBar->addMenu("编辑(&E)");
    editMenu->addAction("添加图书", this, &MainWindow::onAddBook);
    editMenu->addAction("编辑图书", this, &MainWindow::onEditBook);
    editMenu->addAction("删除图书", this, &MainWindow::onDeleteBook);

    // 视图菜单
    QMenu *viewMenu = menuBar->addMenu("视图(&V)");

    // 主题子菜单
    QMenu *themeMenu = viewMenu->addMenu("主题");
    QAction *lightAction = themeMenu->addAction("浅色模式");
    QAction *darkAction = themeMenu->addAction("深色模式");
    QAction *systemAction = themeMenu->addAction("跟随系统");

    connect(lightAction, &QAction::triggered, []()
    {
        ThemeManager::instance().setTheme(ThemeManager::Light);
    });
    connect(darkAction, &QAction::triggered, []()
    {
        ThemeManager::instance().setTheme(ThemeManager::Dark);
    });
    connect(systemAction, &QAction::triggered, []()
    {
        ThemeManager::instance().setTheme(ThemeManager::System);
    });

    // 帮助菜单
    QMenu *helpMenu = menuBar->addMenu("帮助(&H)");
    helpMenu->addAction("关于", [this]()
    {
        QMessageBox::about(this, "关于",
                           "图书管理系统 v1.0\n\n"
                           "基于 Qt Fusion 样式开发\n"
                           "支持浅色/深色主题切换");
    });
}

void MainWindow::createToolBar()
{
    QToolBar *toolBar = addToolBar("主工具栏");
    toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

    toolBar->addAction(m_addButton->icon(), "添加", this, &MainWindow::onAddBook);
    toolBar->addAction(m_editButton->icon(), "编辑", this, &MainWindow::onEditBook);
    toolBar->addAction(m_deleteButton->icon(), "删除", this, &MainWindow::onDeleteBook);
    toolBar->addSeparator();

    // 主题切换快捷按钮
    QAction *themeAction = toolBar->addAction("切换主题");
    connect(themeAction, &QAction::triggered, [this]()
    {
        auto currentTheme = ThemeManager::instance().currentTheme();
        ThemeManager::Theme newTheme = (currentTheme == ThemeManager::Dark) ?
                                       ThemeManager::Light : ThemeManager::Dark;
        ThemeManager::instance().setTheme(newTheme);
    });
}

void MainWindow::createStatusBar()
{
    QStatusBar *statusBar = this->statusBar();

    m_bookCountLabel = new QLabel("图书总数: 0", this);
    m_themeLabel = new QLabel("主题: 浅色", this);

    statusBar->addWidget(m_bookCountLabel);
    statusBar->addPermanentWidget(m_themeLabel);
}

void MainWindow::addSampleData()
{
    QList<QStringList> books =
    {
        {"C++ Primer", "Stanley B. Lippman", "978-0321714114", "2012"},
        {"Effective Modern C++", "Scott Meyers", "978-1491903995", "2014"},
        {"设计模式", "Erich Gamma", "978-7111075752", "2000"},
        {"算法导论", "Thomas H. Cormen", "978-0262033848", "2009"},
        {"Qt 5.9 C++开发指南", "王维波", "978-7115456533", "2017"},
        {"深入理解计算机系统", "Randal E. Bryant", "978-0134092669", "2015"}
    };

    for (const auto &book : books)
    {
        QList<QStandardItem *> items;
        for (const QString &field : book)
        {
            items.append(new QStandardItem(field));
        }
        m_model->appendRow(items);
    }
}

void MainWindow::onAddBook()
{
    BookDialog dialog(this);
    ThemeManager::instance().applyToNewWindow(&dialog);
    if (dialog.exec() == QDialog::Accepted)
    {
        QList<QStandardItem *> items;
        items.append(new QStandardItem(dialog.title()));
        items.append(new QStandardItem(dialog.author()));
        items.append(new QStandardItem(dialog.isbn()));
        items.append(new QStandardItem(dialog.year()));
        m_model->appendRow(items);
        updateBookCount();
    }
}

void MainWindow::onEditBook()
{
    QModelIndexList selection = m_tableView->selectionModel()->selectedRows();
    if (selection.isEmpty())
    {
        QMessageBox::warning(this, "警告", "请先选择要编辑的图书。");
        return;
    }

    int row = selection.first().row();
    BookDialog dialog(this);
    dialog.setTitle(m_model->item(row, 0)->text());
    dialog.setAuthor(m_model->item(row, 1)->text());
    dialog.setIsbn(m_model->item(row, 2)->text());
    dialog.setYear(m_model->item(row, 3)->text());

    ThemeManager::instance().applyToNewWindow(&dialog);

    if (dialog.exec() == QDialog::Accepted)
    {
        m_model->item(row, 0)->setText(dialog.title());
        m_model->item(row, 1)->setText(dialog.author());
        m_model->item(row, 2)->setText(dialog.isbn());
        m_model->item(row, 3)->setText(dialog.year());
    }
}

void MainWindow::onDeleteBook()
{
    QModelIndexList selection = m_tableView->selectionModel()->selectedRows();
    if (selection.isEmpty())
    {
        QMessageBox::warning(this, "警告", "请先选择要删除的图书。");
        return;
    }

    int row = selection.first().row();
    QString bookTitle = m_model->item(row, 0)->text();

    if (QMessageBox::question(this, "确认删除",
                              QString("确定要删除图书《%1》吗？").arg(bookTitle)) == QMessageBox::Yes)
    {
        m_model->removeRow(row);
        updateBookCount();
    }
}

void MainWindow::onSearchBooks()
{
    QString keyword = m_searchEdit->text().trimmed();
    if (keyword.isEmpty())
    {
        // 显示所有行
        for (int i = 0; i < m_model->rowCount(); ++i)
        {
            m_tableView->setRowHidden(i, false);
        }
        return;
    }

    int searchColumn = m_searchCombo->currentIndex();

    for (int i = 0; i < m_model->rowCount(); ++i)
    {
        QStandardItem *item = m_model->item(i, searchColumn);
        bool matches = item && item->text().contains(keyword, Qt::CaseInsensitive);
        m_tableView->setRowHidden(i, !matches);
    }
}

void MainWindow::onThemeChanged()
{
    auto theme = ThemeManager::instance().currentTheme();
    QString themeText = "浅色";
    if (theme == ThemeManager::Dark)
    {
        themeText = "深色";
    }
    else if (theme == ThemeManager::System)
    {
        themeText = "跟随系统";
    }
    m_themeLabel->setText("主题: " + themeText);
    ThemeManager::instance().applyToNewWindow(this);
}

void MainWindow::updateBookCount()
{
    m_bookCountLabel->setText(QString("图书总数: %1").arg(m_model->rowCount()));
}
