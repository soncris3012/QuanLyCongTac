#pragma once

#include "ui/widgets/PaginationBar.h"

#include <QComboBox>
#include <QTableWidget>
#include <QWidget>

namespace Ui {

class BaoCaoTapThePage : public QWidget {
    Q_OBJECT
public:
    explicit BaoCaoTapThePage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshBottomTabs();
    void onNopBaoCao();
    void onGhiNhanThamGia();
    void onThemNhanXet();

private:
    QComboBox *m_cvFilter = nullptr;
    QComboBox *m_dvFilter = nullptr;
    QComboBox *m_kqFilter = nullptr;
    QTableWidget *m_table = nullptr;
    QTableWidget *m_historyTable = nullptr;
    QTableWidget *m_thamGiaTable = nullptr;
    QTableWidget *m_nhanXetTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class BaoCaoCaNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit BaoCaoCaNhanPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void onNopBaoCao();

private:
    QComboBox *m_vnFilter = nullptr;
    QComboBox *m_kqFilter = nullptr;
    QTableWidget *m_table = nullptr;
    QTableWidget *m_historyTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

} // namespace Ui
