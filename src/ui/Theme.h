#pragma once

#include <QApplication>
#include <QColor>
#include <QFont>
#include <QPalette>
#include <QString>

namespace AppUi {

inline void applyLightFusionTheme(QApplication &app) {
    QPalette pal;
    pal.setColor(QPalette::Window, QColor(QStringLiteral("#edf3fa")));
    pal.setColor(QPalette::WindowText, QColor(QStringLiteral("#13263d")));
    pal.setColor(QPalette::Base, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::AlternateBase, QColor(QStringLiteral("#f6f9fd")));
    pal.setColor(QPalette::ToolTipBase, QColor(QStringLiteral("#ffffe1")));
    pal.setColor(QPalette::ToolTipText, QColor(QStringLiteral("#13263d")));
    pal.setColor(QPalette::Text, QColor(QStringLiteral("#13263d")));
    pal.setColor(QPalette::Button, QColor(QStringLiteral("#e8f1fb")));
    pal.setColor(QPalette::ButtonText, QColor(QStringLiteral("#0d3273")));
    pal.setColor(QPalette::BrightText, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::Highlight, QColor(QStringLiteral("#b7d7fa")));
    pal.setColor(QPalette::HighlightedText, QColor(QStringLiteral("#0b2466")));
    pal.setColor(QPalette::Link, QColor(QStringLiteral("#1d4e9b")));
    pal.setColor(QPalette::Disabled, QPalette::Text, QColor(QStringLiteral("#8ca0b8")));
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(QStringLiteral("#8ca0b8")));
    app.setPalette(pal);

    QFont defaultFont = app.font();
    defaultFont.setPointSize(10);
#ifdef Q_OS_MAC
    defaultFont.setFamily(QStringLiteral("Helvetica Neue"));
    defaultFont.setPointSize(12);
#elif defined(Q_OS_WIN)
    defaultFont.setFamily(QStringLiteral("Segoe UI"));
    defaultFont.setPointSize(9);
#endif
    app.setFont(defaultFont);
}

inline QString mainStyleSheet() {
    return QStringLiteral(R"QSS(
        QMainWindow {
            background-color: #e9f0f8;
        }
        QMenuBar {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #e5f0fc, stop:1 #c4dbf6);
            border-top: 1px solid #a9c6e8;
            border-bottom: 1px solid #96b5db;
            color: #0b2466;
            font-weight: 600;
            padding: 2px 6px;
            min-height: 26px;
        }
        QMenuBar::item {
            background: transparent;
            padding: 4px 12px;
            margin: 1px 2px;
            border-radius: 3px;
            color: #0b2466;
        }
        QMenuBar::item:selected {
            background: #b9d6f8;
            border: 1px solid #82aee2;
        }
        QMenu {
            background-color: #ffffff;
            border: 1px solid #96b5db;
            padding: 4px 0px;
            color: #13263d;
        }
        QMenu::item {
            padding: 5px 24px 5px 18px;
        }
        QMenu::item:selected {
            background-color: #dbeafe;
            color: #0b2466;
        }
        QMenu::separator {
            height: 1px;
            background: #d5e2f0;
            margin: 3px 8px;
        }

        /* Left sidebar tree */
        QTreeWidget#SidebarTree {
            background-color: #ffffff;
            border: 1px solid #b5cbe4;
            color: #162b46;
            outline: none;
            font-size: 12px;
        }
        QTreeWidget#SidebarTree::item {
            padding: 4px 6px;
            border-radius: 2px;
        }
        QTreeWidget#SidebarTree::item:hover {
            background-color: #ebf3fc;
        }
        QTreeWidget#SidebarTree::item:selected {
            background-color: #2f77cf;
            color: #ffffff;
            font-weight: 600;
        }

        /* Content card container */
        QFrame#PageContainer {
            background-color: #ffffff;
            border: 1px solid #b5cbe4;
        }
        QFrame#PageHeaderBar {
            background-color: #f7faff;
            border-bottom: 1px solid #d7e4f2;
        }
        QLabel#PageTitleLabel {
            color: #0d3273;
            font-size: 16px;
            font-weight: 700;
        }
        QFrame#FilterBar {
            background-color: #f3f7fc;
            border-bottom: 1px solid #d5e2f0;
        }
        QLabel {
            color: #162b46;
        }

        /* Action buttons */
        QPushButton[btnRole="action"], QPushButton#SearchBtn {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffffff, stop:1 #dceafa);
            border: 1px solid #8eb1d8;
            border-radius: 3px;
            color: #0d3273;
            font-weight: 600;
            padding: 4px 12px;
            min-height: 22px;
        }
        QPushButton[btnRole="action"]:hover, QPushButton#SearchBtn:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffffff, stop:1 #c6def8);
            border-color: #5c8ec9;
        }
        QPushButton[btnRole="action"]:pressed, QPushButton#SearchBtn:pressed {
            background: #bed8f6;
        }
        QPushButton[btnRole="action"]:disabled {
            background: #f1f5f9;
            border-color: #cbd5e1;
            color: #94a3b8;
        }

        QPushButton[btnRole="primary"] {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2862ba, stop:1 #164085);
            border: 1px solid #113573;
            border-radius: 3px;
            color: #ffffff;
            font-weight: 600;
            padding: 4px 14px;
            min-height: 22px;
        }
        QPushButton[btnRole="primary"]:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #3271cf, stop:1 #1b4d9d);
        }
        QPushButton[btnRole="danger"] {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #fff5f5, stop:1 #fed7d7);
            border: 1px solid #e08e8e;
            border-radius: 3px;
            color: #8b1d1d;
            font-weight: 600;
            padding: 4px 12px;
            min-height: 22px;
        }
        QPushButton[btnRole="danger"]:hover {
            background: #fecaca;
        }

        /* Inputs */
        QLineEdit, QComboBox, QDateEdit, QTimeEdit, QDateTimeEdit, QSpinBox, QTextEdit, QPlainTextEdit {
            background-color: #ffffff;
            border: 1px solid #aec5de;
            border-radius: 2px;
            padding: 3px 6px;
            color: #13263d;
            selection-background-color: #b7d7fa;
            selection-color: #0b2466;
        }
        QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QTimeEdit:focus, QDateTimeEdit:focus, QTextEdit:focus, QPlainTextEdit:focus {
            border-color: #3b82d6;
        }

        /* Main data table & tree table */
        QTableWidget, QTreeWidget#OrgTree {
            background-color: #ffffff;
            alternate-background-color: #f6f9fd;
            gridline-color: #dce6f2;
            border: none;
            color: #13263d;
            selection-background-color: #b7d7fa;
            selection-color: #0b2466;
            outline: none;
        }
        QTableWidget::item, QTreeWidget#OrgTree::item {
            padding: 3px 6px;
        }
        QTableWidget::item:selected, QTreeWidget#OrgTree::item:selected {
            background-color: #b7d7fa;
            color: #0b2466;
        }
        QHeaderView::section {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #1d4e9b, stop:1 #113573);
            color: #ffffff;
            font-weight: 700;
            padding: 5px 8px;
            border: none;
            border-right: 1px solid #3568b5;
            border-bottom: 1px solid #0d2b5e;
            min-height: 24px;
        }

        /* Detail tabs */
        QTabWidget::pane {
            border: 1px solid #b5cbe4;
            background-color: #ffffff;
            top: -1px;
        }
        QTabBar::tab {
            background: #e9f2fc;
            border: 1px solid #b5cbe4;
            border-bottom: none;
            padding: 5px 14px;
            margin-right: 2px;
            color: #0d3273;
            font-weight: 600;
        }
        QTabBar::tab:selected {
            background: #ffffff;
            color: #0b2466;
            border-top: 2px solid #1d4e9b;
        }

        /* Pagination bar */
        QFrame#PaginationBar {
            background-color: #eef4fb;
            border-top: 1px solid #c5d8ec;
        }
        QPushButton[pageBtn="nav"] {
            background: transparent;
            border: 1px solid transparent;
            border-radius: 2px;
            color: #2b4c7e;
            padding: 2px 7px;
            min-width: 22px;
        }
        QPushButton[pageBtn="nav"]:hover:!disabled {
            background: #dbeafe;
            border-color: #93b8e8;
        }
        QPushButton[pageBtn="nav"]:disabled {
            color: #9fb1c6;
        }
        QPushButton[pageBtn="num"] {
            background: #ffffff;
            border: 1px solid #adc5e0;
            border-radius: 2px;
            color: #0d3273;
            padding: 2px 7px;
            min-width: 22px;
        }
        QPushButton[pageBtn="num"][active="true"] {
            background: #2f77cf;
            border-color: #1d4e9b;
            color: #ffffff;
            font-weight: 700;
        }

        /* Status bar */
        QStatusBar {
            background-color: #73a608;
            border-top: 1px solid #598204;
            color: #ffffff;
            font-weight: 600;
            min-height: 24px;
        }
        QStatusBar::item {
            border: none;
        }
    )QSS");
}

} // namespace AppUi
