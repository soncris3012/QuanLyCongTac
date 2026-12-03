#pragma once

#include "ui/widgets/PaginationBar.h"

#include <QComboBox>
#include <QLineEdit>
#include <QTabWidget>
#include <QTableWidget>
#include <QTreeWidget>
#include <QWidget>

namespace Ui {

class DonViPage : public QWidget {
    Q_OBJECT
public:
    explicit DonViPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onThem();
    void onSua();
    void onDaoTrangThai();

private:
    QLineEdit *m_searchFilter = nullptr;
    QComboBox *m_capFilter = nullptr;
    QTreeWidget *m_tree = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class QuanNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit QuanNhanPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshQuaTrinh();
    void onThem();
    void onDieuChuyen();

private:
    QLineEdit *m_keyFilter = nullptr;
    QComboBox *m_dvFilter = nullptr;
    QComboBox *m_cbFilter = nullptr;
    QComboBox *m_cvFilter = nullptr;
    QTableWidget *m_table = nullptr;
    QTableWidget *m_qtTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class DanhMucPage : public QWidget {
    Q_OBJECT
public:
    explicit DanhMucPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onThemDanhMuc();

private:
    QLineEdit *m_searchFilter = nullptr;
    QTabWidget *m_tabs = nullptr;
    QTableWidget *m_capBacTable = nullptr;
    QTableWidget *m_chucVuTable = nullptr;
    QTableWidget *m_mucDgTable = nullptr;
    QTableWidget *m_chucNangTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

} // namespace Ui
