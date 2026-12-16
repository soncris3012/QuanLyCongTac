#include "ui/widgets/TableHelpers.h"

#include "data/MockRepository.h"

#include <QFile>
#include <QFileDialog>
#include <QFontMetrics>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QStandardPaths>
#include <algorithm>

namespace AppUi {

StandardPageShell createStandardPageShell(QWidget *parentPage, const QString &titleUpper) {
    StandardPageShell shell;

    auto *outerLayout = new QVBoxLayout(parentPage);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    shell.container = new QFrame(parentPage);
    shell.container->setObjectName(QStringLiteral("PageContainer"));
    outerLayout->addWidget(shell.container);

    auto *cardLayout = new QVBoxLayout(shell.container);
    cardLayout->setContentsMargins(0, 0, 0, 0);
    cardLayout->setSpacing(0);

    // Hang 1: Tieu de trang + cum nut hanh dong
    auto *headerBar = new QFrame(shell.container);
    headerBar->setObjectName(QStringLiteral("PageHeaderBar"));
    headerBar->setMinimumHeight(40);
    auto *headerLayout = new QHBoxLayout(headerBar);
    headerLayout->setContentsMargins(12, 6, 12, 6);
    headerLayout->setSpacing(8);

    auto *titleLabel = new QLabel(titleUpper, headerBar);
    titleLabel->setObjectName(QStringLiteral("PageTitleLabel"));
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch(1);

    shell.actionLayout = new QHBoxLayout();
    shell.actionLayout->setContentsMargins(0, 0, 0, 0);
    shell.actionLayout->setSpacing(6);
    headerLayout->addLayout(shell.actionLayout);

    cardLayout->addWidget(headerBar);

    // Hang 2: Thanh bo loc
    auto *filterBar = new QFrame(shell.container);
    filterBar->setObjectName(QStringLiteral("FilterBar"));
    shell.filterLayout = new QHBoxLayout(filterBar);
    shell.filterLayout->setContentsMargins(12, 6, 12, 6);
    shell.filterLayout->setSpacing(8);
    cardLayout->addWidget(filterBar);

    // Hang 3 + 4: Than bang + splitter chi tiet + phan trang
    auto *bodyHost = new QWidget(shell.container);
    shell.bodyLayout = new QVBoxLayout(bodyHost);
    shell.bodyLayout->setContentsMargins(0, 0, 0, 0);
    shell.bodyLayout->setSpacing(0);
    cardLayout->addWidget(bodyHost, 1);

    return shell;
}

QPushButton *makeActionButton(const QString &text, QWidget *parent, const QString &role) {
    auto *btn = new QPushButton(text, parent);
    btn->setProperty("btnRole", role);
    btn->setCursor(Qt::PointingHandCursor);
    return btn;
}

QPushButton *makeSearchButton(QWidget *parent) {
    auto *btn = new QPushButton(QStringLiteral("Tìm kiếm"), parent);
    btn->setObjectName(QStringLiteral("SearchBtn"));
    btn->setCursor(Qt::PointingHandCursor);
    return btn;
}

void setupDataTable(QTableWidget *table,
                    const QStringList &headers,
                    bool hasCheckBoxCol,
                    const QList<int> &colWidths,
                    int stretchCol) {
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setAlternatingRowColors(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(28);
    table->setShowGrid(true);
    table->setWordWrap(false);

    auto *hh = table->horizontalHeader();
    hh->setHighlightSections(false);
    hh->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    hh->setStretchLastSection(stretchCol < 0);

    QFont headerFont = hh->font();
    headerFont.setBold(true);
    const QFontMetrics fm(headerFont);
    QVariantList minWidths;

    for (int c = 0; c < headers.size(); ++c) {
        if (hasCheckBoxCol && c == 0) {
            hh->setSectionResizeMode(0, QHeaderView::Fixed);
            table->setColumnWidth(0, 34);
            minWidths.push_back(34);
            continue;
        }
        if (c == stretchCol) {
            hh->setSectionResizeMode(c, QHeaderView::Stretch);
            const int sw = std::max(180, (c < colWidths.size() ? colWidths[c] : 220));
            table->setColumnWidth(c, sw);
            minWidths.push_back(sw);
        } else {
            hh->setSectionResizeMode(c, QHeaderView::Interactive);
            const int hdrW = fm.horizontalAdvance(headers[c]) + 26;
            const int cfgW = (c < colWidths.size() && colWidths[c] > 0) ? colWidths[c] : 90;
            const int finalW = std::max(hdrW, cfgW);
            table->setColumnWidth(c, finalW);
            minWidths.push_back(finalW);
        }
    }
    table->setProperty("_minColWidths", minWidths);
}

void adjustTableColumns(QTableWidget *table, int stretchCol, bool hasCheckBoxCol, int maxColWidth) {
    auto *hh = table->horizontalHeader();
    QFont headerFont = hh->font();
    headerFont.setBold(true);
    const QFontMetrics hdrFm(headerFont);
    const QFontMetrics cellFm(table->font());
    const QVariantList minWidths = table->property("_minColWidths").toList();

    for (int c = 0; c < table->columnCount(); ++c) {
        if ((hasCheckBoxCol && c == 0) || c == stretchCol) continue;
        auto *hi = table->horizontalHeaderItem(c);
        const int hdrW = hdrFm.horizontalAdvance(hi ? hi->text() : QString()) + 26;
        const int cfgW = (c < minWidths.size()) ? minWidths[c].toInt() : 90;
        int maxCellW = 0;
        for (int r = 0; r < table->rowCount(); ++r) {
            if (auto *it = table->item(r, c)) {
                maxCellW = std::max(maxCellW, cellFm.horizontalAdvance(it->text()) + 20);
            }
        }
        const int w = std::max({hdrW, std::min(cfgW, maxColWidth), std::min(maxCellW, maxColWidth)});
        table->setColumnWidth(c, w);
    }
}

void setCheckCell(QTableWidget *table, int row, qint64 id, const QString &strId) {
    auto *item = new QTableWidgetItem();
    item->setData(Qt::UserRole, id);
    item->setData(Qt::UserRole + 1, strId);
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    table->setItem(row, 0, item);

    auto *host = new QWidget(table);
    host->setAttribute(Qt::WA_TranslucentBackground);
    auto *lay = new QHBoxLayout(host);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setAlignment(Qt::AlignCenter);

    auto *cb = new QCheckBox(host);
    cb->setProperty("rowId", id);
    cb->setProperty("rowStrId", strId);
    cb->setCursor(Qt::PointingHandCursor);
    lay->addWidget(cb);

    table->setCellWidget(row, 0, host);
}

QList<qint64> checkedRowIds(const QTableWidget *table) {
    QList<qint64> ids;
    for (int r = 0; r < table->rowCount(); ++r) {
        if (QWidget *w = table->cellWidget(r, 0)) {
            if (QCheckBox *cb = w->findChild<QCheckBox *>()) {
                if (cb->isChecked()) {
                    ids.push_back(cb->property("rowId").toLongLong());
                }
            }
        }
    }
    return ids;
}

qint64 activeRowId(const QTableWidget *table) {
    const QList<qint64> checked = checkedRowIds(table);
    if (!checked.isEmpty()) return checked.first();
    const int row = table->currentRow();
    if (row >= 0) {
        if (QTableWidgetItem *it = table->item(row, 0)) {
            return it->data(Qt::UserRole).toLongLong();
        }
    }
    return -1;
}

QString activeRowStrId(const QTableWidget *table) {
    for (int r = 0; r < table->rowCount(); ++r) {
        if (QWidget *w = table->cellWidget(r, 0)) {
            if (QCheckBox *cb = w->findChild<QCheckBox *>()) {
                if (cb->isChecked()) {
                    return cb->property("rowStrId").toString();
                }
            }
        }
    }
    const int row = table->currentRow();
    if (row >= 0) {
        if (QTableWidgetItem *it = table->item(row, 0)) {
            return it->data(Qt::UserRole + 1).toString();
        }
    }
    return QString();
}

QTableWidgetItem *setTextCell(QTableWidget *table,
                              int row,
                              int col,
                              const QString &text,
                              Qt::Alignment align,
                              const QColor &fg) {
    auto *item = new QTableWidgetItem(text);
#if QT_VERSION >= QT_VERSION_CHECK(6, 4, 0)
    item->setTextAlignment(align);
#else
    item->setTextAlignment(static_cast<int>(align));
#endif
    item->setToolTip(text);
    if (fg.isValid()) {
        item->setForeground(QBrush(fg));
    }
    table->setItem(row, col, item);
    return item;
}

void populateDonViCombo(QComboBox *combo, bool includeAll, bool onlyBattalionAndCompany, bool activeOnly) {
    const int prevData = combo->currentData().toInt();
    combo->blockSignals(true);
    combo->clear();
    if (includeAll) {
        combo->addItem(QStringLiteral("-- Tất cả --"), 0);
    }
    const auto &repo = Data::MockRepository::instance();
    for (const auto &dv : repo.donVis()) {
        if (activeOnly && !dv.hoatDong) continue;
        if (onlyBattalionAndCompany &&
            dv.capDonVi != QStringLiteral("TIEUDOAN") &&
            dv.capDonVi != QStringLiteral("DAIDOI")) {
            continue;
        }
        const QString prefix = (dv.capDonVi == QStringLiteral("LOPCN")) ? QStringLiteral("   ↳ ") : QString();
        combo->addItem(prefix + repo.tenDonViDayDu(dv.maDonVi), dv.maDonVi);
    }
    if (prevData > 0) {
        const int idx = combo->findData(prevData);
        if (idx >= 0) combo->setCurrentIndex(idx);
    }
    combo->blockSignals(false);
}

bool exportTableToCsv(QWidget *parent,
                      const QTableWidget *table,
                      const QString &defaultFileName,
                      bool skipCheckBoxCol) {
    const QString docsDir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    const QString path = QFileDialog::getSaveFileName(
        parent,
        QStringLiteral("Xuất dữ liệu CSV"),
        docsDir + QStringLiteral("/") + defaultFileName,
        QStringLiteral("CSV UTF-8 (*.csv)"));
    if (path.isEmpty()) return false;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::warning(parent, QStringLiteral("Lỗi xuất tệp"),
                             QStringLiteral("Không thể ghi tệp: %1").arg(file.errorString()));
        return false;
    }

    auto csvEscape = [](QString val) {
        val.replace(QLatin1Char('"'), QStringLiteral("\"\""));
        return QStringLiteral("\"%1\"").arg(val);
    };

    QByteArray out;
    out.append("\xEF\xBB\xBF"); // UTF-8 BOM de Excel hien thi tieng Viet chuan

    const int startCol = skipCheckBoxCol ? 1 : 0;
    QStringList headerCells;
    for (int c = startCol; c < table->columnCount(); ++c) {
        auto *hi = table->horizontalHeaderItem(c);
        headerCells << csvEscape(hi ? hi->text() : QString());
    }
    out.append(headerCells.join(QLatin1Char(',')).toUtf8());
    out.append("\r\n");

    for (int r = 0; r < table->rowCount(); ++r) {
        QStringList rowCells;
        for (int c = startCol; c < table->columnCount(); ++c) {
            auto *it = table->item(r, c);
            rowCells << csvEscape(it ? it->text() : QString());
        }
        out.append(rowCells.join(QLatin1Char(',')).toUtf8());
        out.append("\r\n");
    }

    file.write(out);
    file.close();
    QMessageBox::information(parent, QStringLiteral("Xuất CSV thành công"),
                             QStringLiteral("Đã xuất %1 bản ghi ra tệp:\n%2").arg(table->rowCount()).arg(path));
    return true;
}

void showOpError(QWidget *parent, const QString &title, const QString &msg) {
    QMessageBox::warning(parent, title, msg);
}

} // namespace AppUi
