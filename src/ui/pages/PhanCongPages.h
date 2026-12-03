#pragma once

#include "ui/widgets/PaginationBar.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QWidget>

namespace Ui {

class PhanCongDonViPage : public QWidget {
    Q_OBJECT
public:
    explicit PhanCongDonViPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThem();
    void onSua();
    void onXoa();

private:
    QComboBox *m_cvFilter = nullptr;
    QComboBox *m_dvFilter = nullptr;
    QComboBox *m_vaiTroFilter = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class ViecNhoCaNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit ViecNhoCaNhanPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshAssignees();
    void onChiaViecNho();
    void onGiaoCaNhan();
    void onGoCaNhan();

private:
    QComboBox *m_cvFilter = nullptr;
    QComboBox *m_dvFilter = nullptr;
    QLineEdit *m_tenFilter = nullptr;
    QTableWidget *m_table = nullptr;
    QTableWidget *m_assigneeTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class LichBanPage : public QWidget {
    Q_OBJECT
public:
    explicit LichBanPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThem();
    void onXoa();

private:
    QComboBox *m_dvFilter = nullptr;
    QComboBox *m_loaiFilter = nullptr;
    QLineEdit *m_qnFilter = nullptr;
    QTableWidget *m_table = nullptr;
    PaginationBar *m_pagination = nullptr;
};

} // namespace Ui
