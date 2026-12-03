#pragma once

#include <QLabel>
#include <QMainWindow>
#include <QTreeWidgetItem>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onTreeItemClicked(QTreeWidgetItem *item, int column);
    void onSessionChanged();
    void onDoiMatKhau();
    void onDangXuat();
    void onHuongDan();
    void onGioiThieu();

private:
    void buildSidebarAndPages();

    Ui::MainWindow *ui = nullptr;
    QLabel *m_statusLeftLabel = nullptr;
    QLabel *m_statusRightLabel = nullptr;
};
