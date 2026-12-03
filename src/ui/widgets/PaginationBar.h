#pragma once

#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVector>

namespace Ui {

class PaginationBar : public QFrame {
    Q_OBJECT
public:
    explicit PaginationBar(QWidget *parent = nullptr);

    void setTotalRecords(int total);
    void resetToFirstPage();

    int currentPage() const { return m_currentPage; }
    int pageSize() const { return m_pageSize; }
    int totalRecords() const { return m_totalRecords; }
    int totalPages() const { return m_totalPages; }

    int startIndex() const;
    int endIndex(int total) const;

signals:
    void paginationChanged();

private:
    void rebuildPageButtons();
    void goToPage(int page);

    int m_currentPage = 1;
    int m_pageSize = 20;
    int m_totalRecords = 0;
    int m_totalPages = 1;

    QLabel *m_infoLabel = nullptr;
    QPushButton *m_prevBtn = nullptr;
    QPushButton *m_nextBtn = nullptr;
    QHBoxLayout *m_pageNumLayout = nullptr;
    QVector<QPushButton *> m_pageButtons;
    QComboBox *m_pageSizeCombo = nullptr;
};

} // namespace Ui
