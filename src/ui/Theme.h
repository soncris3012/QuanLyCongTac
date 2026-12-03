#pragma once

#include <QApplication>
#include <QColor>
#include <QFont>
#include <QPalette>
#include <QString>

namespace AppUi {

inline void applyLightFusionTheme(QApplication &app) {
    QPalette pal;
    pal.setColor(QPalette::Window, QColor(QStringLiteral("#f2f3ef")));
    pal.setColor(QPalette::WindowText, QColor(QStringLiteral("#1f2937")));
    pal.setColor(QPalette::Base, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::AlternateBase, QColor(QStringLiteral("#f8faf3")));
    pal.setColor(QPalette::ToolTipBase, QColor(QStringLiteral("#ffffe1")));
    pal.setColor(QPalette::ToolTipText, QColor(QStringLiteral("#1f2937")));
    pal.setColor(QPalette::Text, QColor(QStringLiteral("#1f2937")));
    pal.setColor(QPalette::Button, QColor(QStringLiteral("#eceef2")));
    pal.setColor(QPalette::ButtonText, QColor(QStringLiteral("#1e293b")));
    pal.setColor(QPalette::BrightText, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::Highlight, QColor(QStringLiteral("#e4efd1")));
    pal.setColor(QPalette::HighlightedText, QColor(QStringLiteral("#162b46")));
    pal.setColor(QPalette::Link, QColor(QStringLiteral("#2b5d9e")));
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
            background-color: #f2f3ef;
        }
        QFrame#bannerFrame {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffffff, stop:1 #f4f6ef);
            border-bottom: 2px solid #b81d24;
        }
        QMenuBar, QMenuBar#topMenuBar {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2b5d9e, stop:1 #18427a);
            border-bottom: 1px solid #11315c;
            color: #ffffff;
            font-weight: 600;
            padding: 2px 6px;
            min-height: 27px;
        }
        QMenuBar::item, QMenuBar#topMenuBar::item {
            background: transparent;
            padding: 4px 12px;
            margin: 1px 2px;
            border-radius: 3px;
            color: #ffffff;
        }
        QMenuBar::item:selected, QMenuBar#topMenuBar::item:selected {
            background: rgba(255, 255, 255, 0.18);
            border: 1px solid #7ca8e0;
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

        /* Left sidebar tree */
        QTreeWidget#SidebarTree {
            background-color: #ffffff;
            border: 1px solid #cdd4dc;
            color: #1f2937;
            outline: none;
            font-size: 12px;
        }
        QTreeWidget#SidebarTree::item {
            padding: 4px 6px;
            border-radius: 2px;
        }
        QTreeWidget#SidebarTree::item:hover {
            background-color: #f1f5ea;
        }
        QTreeWidget#SidebarTree::item:selected {
            background-color: #e6f0fa;
            color: #b81d24;
            font-weight: 700;
        }

        /* Content card container */
        QFrame#PageContainer {
            background-color: #ffffff;
            border: 1px solid #cdd4dc;
        }
        QFrame#PageHeaderBar {
            background-color: #f7f8f5;
            border-bottom: 1px solid #d5dbe2;
        }
        QLabel#PageTitleLabel {
            color: #b81d24;
            font-size: 15px;
            font-weight: 700;
        }
        QFrame#FilterBar {
            background-color: #fafbf9;
            border-bottom: 1px solid #dfe4ea;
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
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2b5d9e, stop:1 #18427a);
            border: 1px solid #11315c;
            border-radius: 3px;
            color: #ffffff;
            font-weight: 600;
            padding: 4px 14px;
            min-height: 22px;
        }
        QPushButton[btnRole="primary"]:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #356db6, stop:1 #1f4f90);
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
            border-color: #2b5d9e;
        }

        /* Military Olive-Green Data Table Header + Crisp Grid */
        QTableWidget, QTreeWidget#OrgTree {
            background-color: #ffffff;
            alternate-background-color: #f8faf3;
            gridline-color: #dfe4ea;
            border: none;
            color: #1f2937;
            selection-background-color: #e4efd1;
            selection-color: #162b46;
            outline: none;
        }
        QTableWidget::item, QTreeWidget#OrgTree::item {
            padding: 3px 6px;
        }
        QTableWidget::item:selected, QTreeWidget#OrgTree::item:selected {
            background-color: #e4efd1;
            color: #162b46;
        }
        QHeaderView::section {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #8da82e, stop:1 #6e871b);
            color: #ffffff;
            font-weight: 700;
            padding: 5px 8px;
            border: none;
            border-right: 1px solid #a6bf4b;
            border-bottom: 1px solid #596f13;
            min-height: 24px;
        }

        /* Detail tabs */
        QTabWidget::pane {
            border: 1px solid #cdd4dc;
            background-color: #ffffff;
            top: -1px;
        }
        QTabBar::tab {
            background: #f2f5ed;
            border: 1px solid #cdd4dc;
            border-bottom: none;
            padding: 5px 14px;
            margin-right: 2px;
            color: #365314;
            font-weight: 600;
        }
        QTabBar::tab:selected {
            background: #ffffff;
            color: #b81d24;
            border-top: 2px solid #7c9821;
        }

        /* Pagination bar */
        QFrame#PaginationBar {
            background-color: #f2f3ef;
            border-top: 1px solid #cdd4dc;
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
            background: #b81d24;
            border-color: #8f141a;
            color: #ffffff;
            font-weight: 700;
        }

        /* Crimson military footer status bar */
        QStatusBar {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #c22026, stop:1 #961419);
            border-top: 1px solid #7f0f13;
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
