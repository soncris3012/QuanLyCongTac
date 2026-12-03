#pragma once

#include "ui/widgets/PaginationBar.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QWidget>

namespace Ui {

class HoSoDuyetPage : public QWidget {
    Q_OBJECT
public:
    explicit HoSoDuyetPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void updateActionButtons();
    void onAction(const QString &actionCode);

private:
    QLineEdit *m_keyFilter = nullptr;
    QComboBox *m_trangThaiFilter = nullptr;
    QComboBox *m_dvChoFilter = nullptr;

    QPushButton *m_tiepNhanBtn = nullptr;
    QPushButton *m_chuyenBtn = nullptr;
    QPushButton *m_duyetBtn = nullptr;
    QPushButton *m_tuChoiBtn = nullptr;

    QTableWidget *m_table = nullptr;
    QTableWidget *m_historyTable = nullptr;
    PaginationBar *m_pagination = nullptr;
};

} // namespace Ui
