#pragma once

#include "ui/widgets/PaginationBar.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QWidget>

namespace Ui {

class KeHoachPage : public QWidget {
    Q_OBJECT
public:
    explicit KeHoachPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void updateActionButtons();
    void onLapKeHoach();
    void onSuaKeHoach();
    void onXoaKeHoach();
    void onTrinhHoSo();

private:
    QLineEdit *m_tenFilter = nullptr;
    QComboBox *m_donViFilter = nullptr;
    QComboBox *m_trangThaiFilter = nullptr;
    QPushButton *m_suaBtn = nullptr;
    QPushButton *m_xoaBtn = nullptr;
    QPushButton *m_trinhBtn = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class CongViecPage : public QWidget {
    Q_OBJECT
public:
    explicit CongViecPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshDetailTabs();
    void updateActionButtons();
    void onThemCongViec();
    void onSuaCongViec();
    void onXoaCongViec();
    void onPhanCong();
    void onTrinhHoSo();
    void onXuatCsv();

private:
    void reloadKeHoachFilter();

    QComboBox *m_keHoachFilter = nullptr;
    QRadioButton *m_loaiAllRadio = nullptr;
    QRadioButton *m_loaiKeHoachRadio = nullptr;
    QRadioButton *m_loaiThuongXuyenRadio = nullptr;
    QRadioButton *m_loaiDotXuatRadio = nullptr;
    QPushButton *m_suaBtn = nullptr;
    QPushButton *m_xoaBtn = nullptr;
    QPushButton *m_phanCongBtn = nullptr;
    QPushButton *m_trinhBtn = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;

    QTabWidget *m_detailTabs = nullptr;
    QTableWidget *m_pcdvTable = nullptr;
    QTableWidget *m_viecNhoTable = nullptr;
    QTableWidget *m_baoCaoTable = nullptr;
    QTableWidget *m_duyetTable = nullptr;
};

class MauCongViecPage : public QWidget {
    Q_OBJECT
public:
    explicit MauCongViecPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThemMau();
    void onSuaMau();
    void onXoaMau();

private:
    QLineEdit *m_tenFilter = nullptr;
    QComboBox *m_cheDoFilter = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class LichDinhKyPage : public QWidget {
    Q_OBJECT
public:
    explicit LichDinhKyPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThemLich();
    void onSuaLich();
    void onDaoTrangThai();
    void onSinhCongViec();

private:
    QComboBox *m_donViFilter = nullptr;
    QComboBox *m_hoatDongFilter = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;
};

} // namespace Ui
