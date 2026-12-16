#include "ui/widgets/PaginationBar.h"
#include "ui_PaginationBar.h"

#include <QStyle>
#include <algorithm>

PaginationBar::PaginationBar(QWidget *parent)
    : QFrame(parent), ui(new Ui::PaginationBar) {
    ui->setupUi(this);

    // Xoa nut xem truoc thiet ke trong pageNumLayout truoc khi dung nut trang dong
    while (QLayoutItem *it = ui->pageNumLayout->takeAt(0)) {
        if (QWidget *w = it->widget()) {
            w->deleteLater();
        }
        delete it;
    }

    ui->pageSizeCombo->addItem(QStringLiteral("20"), 20);
    ui->pageSizeCombo->addItem(QStringLiteral("50"), 50);
    ui->pageSizeCombo->addItem(QStringLiteral("100"), 100);

    connect(ui->prevBtn, &QPushButton::clicked, this, [this]() { goToPage(m_currentPage - 1); });
    connect(ui->nextBtn, &QPushButton::clicked, this, [this]() { goToPage(m_currentPage + 1); });
    connect(ui->pageSizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) {
        m_pageSize = ui->pageSizeCombo->currentData().toInt();
        m_currentPage = 1;
        emit paginationChanged();
    });

    rebuildPageButtons();
}

PaginationBar::~PaginationBar() {
    delete ui;
}

void PaginationBar::setTotalRecords(int total) {
    m_totalRecords = std::max(0, total);
    m_totalPages = std::max(1, (m_totalRecords + m_pageSize - 1) / m_pageSize);
    if (m_currentPage > m_totalPages) m_currentPage = m_totalPages;
    if (m_currentPage < 1) m_currentPage = 1;

    ui->infoLabel->setText(QStringLiteral("Trang %1 trên %2 (%3 bản ghi)")
                               .arg(m_currentPage)
                               .arg(m_totalPages)
                               .arg(m_totalRecords));
    ui->prevBtn->setEnabled(m_currentPage > 1);
    ui->nextBtn->setEnabled(m_currentPage < m_totalPages);
    rebuildPageButtons();
}

void PaginationBar::resetToFirstPage() {
    m_currentPage = 1;
}

int PaginationBar::startIndex() const {
    return (m_currentPage - 1) * m_pageSize;
}

int PaginationBar::endIndex(int total) const {
    return std::min(total, startIndex() + m_pageSize);
}

void PaginationBar::goToPage(int page) {
    const int clamped = std::clamp(page, 1, m_totalPages);
    if (clamped == m_currentPage) return;
    m_currentPage = clamped;
    emit paginationChanged();
}

void PaginationBar::rebuildPageButtons() {
    for (QPushButton *b : m_pageButtons) {
        ui->pageNumLayout->removeWidget(b);
        b->deleteLater();
    }
    m_pageButtons.clear();

    const int maxButtons = 7;
    int startP = std::max(1, m_currentPage - maxButtons / 2);
    int endP = std::min(m_totalPages, startP + maxButtons - 1);
    if (endP - startP + 1 < maxButtons) {
        startP = std::max(1, endP - maxButtons + 1);
    }

    for (int p = startP; p <= endP; ++p) {
        auto *btn = new QPushButton(QString::number(p), ui->pageNumHost);
        btn->setProperty("pageBtn", "num");
        btn->setProperty("active", p == m_currentPage ? "true" : "false");
        btn->setCursor(Qt::PointingHandCursor);
        btn->style()->unpolish(btn);
        btn->style()->polish(btn);
        connect(btn, &QPushButton::clicked, this, [this, p]() { goToPage(p); });
        ui->pageNumLayout->addWidget(btn);
        m_pageButtons.push_back(btn);
    }
}
