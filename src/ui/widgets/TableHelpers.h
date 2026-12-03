#pragma once

#include <QCheckBox>
#include <QColor>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QList>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

namespace AppUi {

struct StandardPageShell {
    QFrame *container = nullptr;
    QHBoxLayout *actionLayout = nullptr;
    QHBoxLayout *filterLayout = nullptr;
    QVBoxLayout *bodyLayout = nullptr;
};

StandardPageShell createStandardPageShell(QWidget *parentPage, const QString &titleUpper);

QPushButton *makeActionButton(const QString &text, QWidget *parent = nullptr, const QString &role = QStringLiteral("action"));
QPushButton *makeSearchButton(QWidget *parent = nullptr);

void setupDataTable(QTableWidget *table,
                    const QStringList &headers,
                    bool hasCheckBoxCol = true,
                    const QList<int> &colWidths = {},
                    int stretchCol = -1);

void adjustTableColumns(QTableWidget *table, int stretchCol, bool hasCheckBoxCol = true, int maxColWidth = 240);

void setCheckCell(QTableWidget *table, int row, qint64 id, const QString &strId = QString());
QList<qint64> checkedRowIds(const QTableWidget *table);
qint64 activeRowId(const QTableWidget *table);
QString activeRowStrId(const QTableWidget *table);

QTableWidgetItem *setTextCell(QTableWidget *table,
                              int row,
                              int col,
                              const QString &text,
                              Qt::Alignment align = Qt::AlignLeft | Qt::AlignVCenter,
                              const QColor &fg = QColor());

void populateDonViCombo(QComboBox *combo,
                        bool includeAll = true,
                        bool onlyBattalionAndCompany = false,
                        bool activeOnly = true);

bool exportTableToCsv(QWidget *parent,
                      const QTableWidget *table,
                      const QString &defaultFileName,
                      bool skipCheckBoxCol = true);

void showOpError(QWidget *parent, const QString &title, const QString &msg);

} // namespace AppUi
