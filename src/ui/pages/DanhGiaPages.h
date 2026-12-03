#pragma once

#include "ui/widgets/PaginationBar.h"

#include <QComboBox>
#include <QTableWidget>
#include <QWidget>

namespace Ui {

class DanhGiaTapThePage : public QWidget {
    Q_OBJECT
public:
    explicit DanhGiaTapThePage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void onDanhGia();

private:
    QComboBox *m_dvFilter = nullptr;
    QComboBox *m_cheDoFilter = nullptr;
    QTableWidget *m_table = nullptr;
    QTableWidget *m_historyTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

class DanhGiaCaNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit DanhGiaCaNhanPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void onDanhGia();

private:
    QComboBox *m_cheDoFilter = nullptr;
    QTableWidget *m_table = nullptr;
    QTableWidget *m_historyTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

} // namespace Ui
