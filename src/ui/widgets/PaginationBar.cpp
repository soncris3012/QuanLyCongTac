#include "ui/widgets/PaginationBar.h"

#include <QStyle>
#include <algorithm>

namespace Ui {

PaginationBar::PaginationBar(QWidget *parent)
    : QFrame(parent) {
    setObjectName(QStringLiteral("PaginationBar"));
    setFixedHeight(34);

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(10, 3, 10, 3);
    mainLayout->setSpacing(6);

    m_infoLabel = new QLabel(QStringLiteral("Trang 1 trên 1 (0 bản ghi)"), this);
    m_infoLabel->setStyleSheet(QStringLiteral("color: #334e6f; font-size: 12px;"));

    m_prevBtn = new QPushButton(QStringLiteral("« Trước"), this);
    m_prevBtn->setProperty("pageBtn", "nav");
    m_prevBtn->setCursor(Qt::PointingHandCursor);
    connect(m_prevBtn, &QPushButton::clicked, this, [this]() { goToPage(m_currentPage - 1); });

    auto *numHost = new QWidget(this);
    m_pageNumLayout = new QHBoxLayout(numHost);
    m_pageNumLayout->setContentsMargins(0, 0, 0, 0);
    m_pageNumLayout->setSpacing(3);

    m_nextBtn = new QPushButton(QStringLiteral("Sau »"), this);
    m_nextBtn->setProperty("pageBtn", "nav");
    m_nextBtn->setCursor(Qt::PointingHandCursor);
    connect(m_nextBtn, &QPushButton::clicked, this, [this]() { goToPage(m_currentPage + 1); });

    auto *sizeLabel = new QLabel(QStringLiteral("Số bản ghi trên một trang:"), this);
    sizeLabel->setStyleSheet(QStringLiteral("color: #334e6f; font-size: 12px;"));

    m_pageSizeCombo = new QComboBox(this);
    m_pageSizeCombo->addItem(QStringLiteral("20"), 20);
    m_pageSizeCombo->addItem(QStringLiteral("50"), 50);
    m_pageSizeCombo->addItem(QStringLiteral("100"), 100);
    m_pageSizeCombo->setFixedWidth(64);
    connect(m_pageSizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) {
        m_pageSize = m_pageSizeCombo->currentData().toInt();
        m_currentPage = 1;
        emit paginationChanged();
    });

    mainLayout->addWidget(m_infoLabel);
    mainLayout->addSpacing(8);
    mainLayout->addWidget(m_prevBtn);
    mainLayout->addWidget(numHost);
    mainLayout->addWidget(m_nextBtn);
    mainLayout->addStretch(1);
    mainLayout->addWidget(sizeLabel);
    mainLayout->addWidget(m_pageSizeCombo);

    rebuildPageButtons();
}

void PaginationBar::setTotalRecords(int total) {
    m_totalRecords = std::max(0, total);
    m_totalPages = std::max(1, (m_totalRecords + m_pageSize - 1) / m_pageSize);
    if (m_currentPage > m_totalPages) {
        m_currentPage = m_totalPages;
    }
    if (m_currentPage < 1) {
        m_currentPage = 1;
    }

    m_infoLabel->setText(QStringLiteral("Trang %1 trên %2 (%3 bản ghi)")
                             .arg(m_currentPage)
                             .arg(m_totalPages)
                             .arg(m_totalRecords));
    m_prevBtn->setEnabled(m_currentPage > 1);
    m_nextBtn->setEnabled(m_currentPage < m_totalPages);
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
        m_pageNumLayout->removeWidget(b);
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
        auto *btn = new QPushButton(QString::number(p), this);
        btn->setProperty("pageBtn", "num");
        btn->setProperty("active", p == m_currentPage ? "true" : "false");
        btn->setCursor(Qt::PointingHandCursor);
        btn->style()->unpolish(btn);
        btn->style()->polish(btn);
        connect(btn, &QPushButton::clicked, this, [this, p]() { goToPage(p); });
        m_pageNumLayout->addWidget(btn);
        m_pageButtons.push_back(btn);
    }
}

} // namespace Ui
