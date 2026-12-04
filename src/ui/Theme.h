#pragma once

#include <QApplication>
#include <QColor>
#include <QFont>
#include <QPalette>
#include <QString>

namespace AppUi {

inline void applyLightFusionTheme(QApplication &app) {
    QPalette pal;
    pal.setColor(QPalette::Window, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::WindowText, QColor(QStringLiteral("#1f2937")));
    pal.setColor(QPalette::Base, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::AlternateBase, QColor(QStringLiteral("#f3f7ea")));
    pal.setColor(QPalette::ToolTipBase, QColor(QStringLiteral("#ffffe1")));
    pal.setColor(QPalette::ToolTipText, QColor(QStringLiteral("#1f2937")));
    pal.setColor(QPalette::Text, QColor(QStringLiteral("#1f2937")));
    pal.setColor(QPalette::Button, QColor(QStringLiteral("#eceef2")));
    pal.setColor(QPalette::ButtonText, QColor(QStringLiteral("#1e293b")));
    pal.setColor(QPalette::BrightText, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::Highlight, QColor(QStringLiteral("#dcebfa")));
    pal.setColor(QPalette::HighlightedText, QColor(QStringLiteral("#111827")));
    pal.setColor(QPalette::Link, QColor(QStringLiteral("#2258a6")));
    pal.setColor(QPalette::Disabled, QPalette::Text, QColor(QStringLiteral("#94a3b8")));
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(QStringLiteral("#94a3b8")));
    app.setPalette(pal);

    QFont defaultFont(QStringLiteral("Tahoma"));
    defaultFont.setStyleHint(QFont::SansSerif);
#ifdef Q_OS_MAC
    defaultFont.setPointSize(12);
#elif defined(Q_OS_WIN)
    defaultFont.setPointSize(9);
#else
    defaultFont.setPointSize(10);
#endif
    app.setFont(defaultFont);
}

inline QString mainStyleSheet() {
    return QStringLiteral(R"QSS(
        * {
            font-family: "Tahoma", "Arial", "Helvetica Neue";
        }
        QMainWindow {
            background-color: #ffffff;
        }
        QFrame#bannerFrame {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffffff, stop:1 #f1f3f6);
            border-bottom: 1px solid #d0d5dd;
        }
        QMenuBar, QMenuBar#topMenuBar {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #3b78ce, stop:1 #2258a6);
            border-bottom: 1px solid #163e78;
            color: #ffffff;
            font-weight: 600;
            padding: 0px 4px;
            min-height: 28px;
        }
        QMenuBar::item, QMenuBar#topMenuBar::item {
            background: transparent;
            padding: 5px 12px;
            margin: 0px;
            border-right: 1px solid rgba(255, 255, 255, 0.26);
            border-radius: 0px;
            color: #ffffff;
        }
        QMenuBar::item:selected, QMenuBar#topMenuBar::item:selected {
            background: rgba(255, 255, 255, 0.16);
        }
        QPushButton[menuCorner="true"] {
            background: transparent;
            border: none;
            border-left: 1px solid rgba(255, 255, 255, 0.26);
            border-radius: 0px;
            color: #ffffff;
            font-weight: 500;
            font-size: 12px;
            padding: 4px 10px;
            min-height: 20px;
        }
        QPushButton[menuCorner="true"]:hover {
            background: rgba(255, 255, 255, 0.16);
        }
        QMenu {
            background-color: #ffffff;
            border: 1px solid #96b5db;
            padding: 4px 0px;
            color: #1f2937;
        }
        QMenu::item {
            padding: 5px 24px 5px 22px;
        }
        QMenu::item:selected {
            background-color: #e6f0fa;
            color: #18427a;
        }
        QMenu::separator {
            height: 1px;
            background: #dce3ea;
            margin: 3px 8px;
        }
        QSplitter#mainSplitter::handle {
            background-color: #c6d0dc;
        }

        /* Left sidebar tree */
        QTreeWidget#SidebarTree {
            background-color: #f4f6f9;
            border: none;
            border-right: 1px solid #c6d0dc;
            color: #1f2937;
            outline: none;
            font-size: 12px;
            padding: 4px 3px;
        }
        QTreeWidget#SidebarTree::item {
            padding: 3px 6px;
            border-radius: 2px;
        }
        QTreeWidget#SidebarTree::item:hover {
            background-color: #e8eff8;
        }
        QTreeWidget#SidebarTree::item:selected {
            background-color: #ddeafa;
            color: #c81018;
            font-weight: 700;
        }

        /* Pure white workspace container */
        QFrame#PageContainer {
            background-color: #ffffff;
            border: none;
        }
        QFrame#PageHeaderBar {
            background-color: transparent;
            border: none;
        }
        QLabel#PageTitleLabel {
            color: #c81018;
            font-size: 15px;
            font-weight: 700;
        }
        QFrame#FilterBar {
            background-color: transparent;
            border: none;
        }
        QLabel {
            color: #1f2937;
        }

        /* Classic silver-gray portal buttons with crisp hover */
        QPushButton[btnRole="action"], QPushButton#SearchBtn {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffffff, stop:1 #e5e8ec);
            border: 1px solid #b4bcc6;
            border-radius: 3px;
            color: #1e293b;
            font-weight: 600;
            padding: 4px 11px;
            min-height: 22px;
        }
        QPushButton[btnRole="action"]:hover, QPushButton#SearchBtn:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffffff, stop:1 #d6e4f5);
            border-color: #6b96ce;
            color: #18427a;
        }
        QPushButton[btnRole="action"]:pressed, QPushButton#SearchBtn:pressed {
            background: #ccd9e8;
        }
        QPushButton[btnRole="action"]:disabled {
            background: #f3f4f6;
            border-color: #d1d5db;
            color: #9ca3af;
        }

        QPushButton[btnRole="primary"] {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #3b78ce, stop:1 #2258a6);
            border: 1px solid #163e78;
            border-radius: 3px;
            color: #ffffff;
            font-weight: 600;
            padding: 4px 14px;
            min-height: 22px;
        }
        QPushButton[btnRole="primary"]:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #4785db, stop:1 #2a65b8);
        }
        QPushButton[btnRole="danger"] {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #fff5f5, stop:1 #fed7d7);
            border: 1px solid #dc8c8c;
            border-radius: 3px;
            color: #991b1b;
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
            border: 1px solid #bcc5d0;
            border-radius: 2px;
            padding: 3px 6px;
            color: #1f2937;
            selection-background-color: #dce9f8;
            selection-color: #18427a;
        }
        QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QTimeEdit:focus, QDateTimeEdit:focus, QTextEdit:focus, QPlainTextEdit:focus {
            border-color: #2258a6;
        }

        /* Chartreuse-Olive Data Table Header + Crisp Framed Grid */
        QTableWidget, QTreeWidget#OrgTree {
            background-color: #ffffff;
            alternate-background-color: #f3f7ea;
            gridline-color: #dde3ea;
            border: 1px solid #c5cdd6;
            color: #1f2937;
            selection-background-color: #dcebfa;
            selection-color: #111827;
            outline: none;
        }
        QTableWidget::item, QTreeWidget#OrgTree::item {
            padding: 3px 6px;
        }
        QTableWidget::item:selected, QTreeWidget#OrgTree::item:selected {
            background-color: #dcebfa;
            color: #111827;
        }
        QHeaderView::section {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #9ec03e, stop:1 #7e9e22);
            color: #ffffff;
            font-weight: 700;
            padding: 5px 8px;
            border: none;
            border-right: 1px solid #b5d457;
            border-bottom: 1px solid #658218;
            min-height: 24px;
        }

        /* Detail tabs */
        QTabWidget::pane {
            border: 1px solid #c5cdd6;
            background-color: #ffffff;
            top: -1px;
        }
        QTabWidget#detailTabs QTableWidget {
            border: none;
        }
        QTabBar::tab {
            background: #f3f6ee;
            border: 1px solid #c5cdd6;
            border-bottom: none;
            padding: 4px 13px;
            margin-right: 2px;
            color: #365314;
            font-weight: 600;
        }
        QTabBar::tab:selected {
            background: #ffffff;
            color: #c81018;
            border-top: 2px solid #7e9e22;
        }

        /* Pagination bar */
        QFrame#PaginationBar {
            background-color: #ffffff;
            border: none;
        }
        QPushButton[pageBtn="nav"] {
            background: transparent;
            border: 1px solid transparent;
            border-radius: 2px;
            color: #374151;
            padding: 2px 7px;
            min-width: 22px;
        }
        QPushButton[pageBtn="nav"]:hover:!disabled {
            background: #e5e7eb;
            border-color: #cbd5e1;
        }
        QPushButton[pageBtn="nav"]:disabled {
            color: #9ca3af;
        }
        QPushButton[pageBtn="num"] {
            background: #ffffff;
            border: 1px solid #c4cbd4;
            border-radius: 2px;
            color: #1f2937;
            padding: 2px 7px;
            min-width: 22px;
        }
        QPushButton[pageBtn="num"][active="true"] {
            background: #c81018;
            border-color: #9e1217;
            color: #ffffff;
            font-weight: 700;
        }

        /* Crimson military footer status bar */
        QStatusBar {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ca1c23, stop:1 #9e1217);
            border-top: 1px solid #820c10;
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
