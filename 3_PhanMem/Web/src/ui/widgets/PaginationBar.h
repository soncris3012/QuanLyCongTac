#pragma once

#include <QFrame>
#include <QPushButton>
#include <QVector>

namespace Ui {
class PaginationBar;
}

class PaginationBar : public QFrame {
    Q_OBJECT
public:
    explicit PaginationBar(QWidget *parent = nullptr);
    ~PaginationBar() override;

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

    Ui::PaginationBar *ui = nullptr;
    int m_currentPage = 1;
    int m_pageSize = 20;
    int m_totalRecords = 0;
    int m_totalPages = 1;
    QVector<QPushButton *> m_pageButtons;
};
