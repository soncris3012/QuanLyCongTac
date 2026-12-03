#pragma once

#include "ui/widgets/PaginationBar.h"

#include <QComboBox>
#include <QLineEdit>
#include <QTableWidget>
#include <QWidget>

namespace Ui {

class TaiKhoanPage : public QWidget {
    Q_OBJECT
public:
    explicit TaiKhoanPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshPermissions();
    void onThemTaiKhoan();
    void onDaoKhoa();
    void onCapQuyen();
    void onThuHoiQuyen();

private:
    QLineEdit *m_keyFilter = nullptr;
    QTableWidget *m_table = nullptr;
    QTableWidget *m_permTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class NhatKyPage : public QWidget {
    Q_OBJECT
public:
    explicit NhatKyPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();

private:
    QLineEdit *m_keyFilter = nullptr;
    QComboBox *m_loaiFilter = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class SaoLuuPage : public QWidget {
    Q_OBJECT
public:
    explicit SaoLuuPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void onGhiNhan();

private:
    QComboBox *m_loaiFilter = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;
};

} // namespace Ui
