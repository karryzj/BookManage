#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QStandardItemModel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QStatusBar>

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void showEvent(QShowEvent *event);

private slots:
    void onAddBook();
    void onEditBook();
    void onDeleteBook();
    void onSearchBooks();
    void onThemeChanged();

private:
    void setupUi();
    void setupModel();
    void setupConnections();
    void createMenus();
    void createToolBar();
    void createStatusBar();
    void addSampleData();
    void updateBookCount();

    // UI 组件
    QTableView *m_tableView;
    QStandardItemModel *m_model;

    QPushButton *m_addButton;
    QPushButton *m_editButton;
    QPushButton *m_deleteButton;

    QLineEdit *m_searchEdit;
    QPushButton *m_searchButton;
    QComboBox *m_searchCombo;

    QLabel *m_bookCountLabel;
    QLabel *m_themeLabel;
};

#endif // MAINWINDOW_H
