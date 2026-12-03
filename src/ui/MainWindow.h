#pragma once

#include "ui/widgets/BannerHeader.h"

#include <QLabel>
#include <QMainWindow>
#include <QStackedWidget>
#include <QTreeWidget>

namespace Ui {

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onTreeItemClicked(QTreeWidgetItem *item, int column);
    void onSessionChanged();
    void onDoiMatKhau();
    void onDangXuat();
    void onHuongDan();
    void onGioiThieu();

private:
    void buildSidebarAndPages();

    BannerHeader *m_banner = nullptr;
    QTreeWidget *m_sidebarTree = nullptr;
    QStackedWidget *m_stacked = nullptr;
    QLabel *m_statusLeftLabel = nullptr;
    QLabel *m_statusRightLabel = nullptr;
};

} // namespace Ui
