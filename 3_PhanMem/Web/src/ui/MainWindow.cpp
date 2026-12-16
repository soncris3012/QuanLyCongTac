#include "ui/MainWindow.h"
#include "ui_MainWindow.h"

#include "data/MockRepository.h"
#include "ui/dialogs/HeThongDialogs.h"
#include "ui/pages/BaoCaoPages.h"
#include "ui/pages/DanhGiaPages.h"
#include "ui/pages/HoSoDuyetPage.h"
#include "ui/pages/KeHoachPages.h"
#include "ui/pages/PhanCongPages.h"
#include "ui/pages/QuanTriPages.h"
#include "ui/pages/ToChucPages.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>
#include <QPushButton>
#include <QTableWidget>
#include <QVector>
#include <QtMath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ui->topMenuBar->setNativeMenuBar(false);
    ui->logoLabel->setPixmap(buildEmblemPixmap(48));

    ui->mainSplitter->setStretchFactor(0, 0);
    ui->mainSplitter->setStretchFactor(1, 1);
    ui->mainSplitter->setSizes({225, 1155});

    auto *cornerHost = new QWidget(ui->topMenuBar);
    auto *cornerLayout = new QHBoxLayout(cornerHost);
    cornerLayout->setContentsMargins(0, 0, 0, 0);
    cornerLayout->setSpacing(0);
    auto makeCornerBtn = [&](const QString &text, const QString &iconPath) {
        auto *btn = new QPushButton(QIcon(iconPath), text, cornerHost);
        btn->setProperty("menuCorner", QStringLiteral("true"));
        btn->setCursor(Qt::PointingHandCursor);
        btn->setFlat(true);
        cornerLayout->addWidget(btn);
        return btn;
    };
    connect(makeCornerBtn(QStringLiteral("Lịch định kỳ"), QStringLiteral(":/icons/calendar.png")),
            &QPushButton::clicked, this, [this]() { selectPageByIndex(3); });
    connect(makeCornerBtn(QStringLiteral("Nhật ký thao tác"), QStringLiteral(":/icons/log.png")),
            &QPushButton::clicked, this, [this]() { selectPageByIndex(16); });
    connect(makeCornerBtn(QStringLiteral("Đổi mật khẩu"), QStringLiteral(":/icons/shield_key.png")),
            &QPushButton::clicked, this, &MainWindow::onDoiMatKhau);
    connect(makeCornerBtn(QStringLiteral("Chuyển tài khoản"), QStringLiteral(":/icons/go.png")),
            &QPushButton::clicked, this, &MainWindow::onDangXuat);
    ui->topMenuBar->setCornerWidget(cornerHost, Qt::TopRightCorner);

    m_statusLeftLabel = new QLabel(QStringLiteral("  © Học viện Kỹ thuật quân sự  |  Tiểu đoàn 1"), this);
    m_statusLeftLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: 600; background: transparent;"));
    m_statusRightLabel = new QLabel(this);
    m_statusRightLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: 500; padding-right: 10px; background: transparent;"));
    ui->statusBar->addWidget(m_statusLeftLabel, 1);
    ui->statusBar->addPermanentWidget(m_statusRightLabel);

    buildSidebarAndPages();

    connect(ui->actChuyenTaiKhoan, &QAction::triggered, this, &MainWindow::onDangXuat);
    connect(ui->actDoiMatKhau, &QAction::triggered, this, &MainWindow::onDoiMatKhau);
    connect(ui->actDangXuat, &QAction::triggered, this, &MainWindow::onDangXuat);
    connect(ui->actThoat, &QAction::triggered, qApp, &QApplication::quit);
    connect(ui->actHuongDan, &QAction::triggered, this, &MainWindow::onHuongDan);
    connect(ui->actGioiThieu, &QAction::triggered, this, &MainWindow::onGioiThieu);
    connect(ui->SidebarTree, &QTreeWidget::itemClicked, this, &MainWindow::onTreeItemClicked);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::sessionChanged, this, &MainWindow::onSessionChanged);

    onSessionChanged();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::buildSidebarAndPages() {
    while (ui->stackedWidget->count() > 0) {
        QWidget *w = ui->stackedWidget->widget(0);
        ui->stackedWidget->removeWidget(w);
        delete w;
    }

    const QVector<QWidget *> pages = {
        new KeHoachPage(ui->stackedWidget),
        new CongViecPage(ui->stackedWidget),
        new MauCongViecPage(ui->stackedWidget),
        new LichDinhKyPage(ui->stackedWidget),
        new PhanCongDonViPage(ui->stackedWidget),
        new ViecNhoCaNhanPage(ui->stackedWidget),
        new LichBanPage(ui->stackedWidget),
        new HoSoDuyetPage(ui->stackedWidget),
        new BaoCaoTapThePage(ui->stackedWidget),
        new BaoCaoCaNhanPage(ui->stackedWidget),
        new DanhGiaTapThePage(ui->stackedWidget),
        new DanhGiaCaNhanPage(ui->stackedWidget),
        new DonViPage(ui->stackedWidget),
        new QuanNhanPage(ui->stackedWidget),
        new DanhMucPage(ui->stackedWidget),
        new TaiKhoanPage(ui->stackedWidget),
        new NhatKyPage(ui->stackedWidget),
        new SaoLuuPage(ui->stackedWidget),
    };
    for (QWidget *p : pages) {
        ui->stackedWidget->addWidget(p);
    }

    const QStringList groupIcons = {
        QStringLiteral(":/icons/folder_plan.png"),
        QStringLiteral(":/icons/assign.png"),
        QStringLiteral(":/icons/dossier.png"),
        QStringLiteral(":/icons/report_group.png"),
        QStringLiteral(":/icons/star_eval.png"),
        QStringLiteral(":/icons/org_tree.png"),
        QStringLiteral(":/icons/shield_key.png"),
    };
    const QStringList leafIcons = {
        QStringLiteral(":/icons/page_plan.png"),
        QStringLiteral(":/icons/task_doc.png"),
        QStringLiteral(":/icons/template.png"),
        QStringLiteral(":/icons/calendar.png"),
        QStringLiteral(":/icons/dept_task.png"),
        QStringLiteral(":/icons/person_task.png"),
        QStringLiteral(":/icons/clock_busy.png"),
        QStringLiteral(":/icons/send.png"),
        QStringLiteral(":/icons/report_group.png"),
        QStringLiteral(":/icons/report_person.png"),
        QStringLiteral(":/icons/check_green.png"),
        QStringLiteral(":/icons/star_eval.png"),
        QStringLiteral(":/icons/org_tree.png"),
        QStringLiteral(":/icons/users.png"),
        QStringLiteral(":/icons/catalog.png"),
        QStringLiteral(":/icons/shield_key.png"),
        QStringLiteral(":/icons/log.png"),
        QStringLiteral(":/icons/backup.png"),
    };

    int nextPageIdx = 0;
    QTreeWidgetItem *firstLeaf = nullptr;
    for (int g = 0; g < ui->SidebarTree->topLevelItemCount(); ++g) {
        QTreeWidgetItem *group = ui->SidebarTree->topLevelItem(g);
        if (g < groupIcons.size()) {
            group->setIcon(0, QIcon(groupIcons[g]));
        }
        group->setData(0, Qt::UserRole, -1);
        QFont f = group->font(0);
        f.setBold(true);
        group->setFont(0, f);
        group->setExpanded(g == 0);

        for (int c = 0; c < group->childCount(); ++c) {
            QTreeWidgetItem *leaf = group->child(c);
            if (nextPageIdx < leafIcons.size()) {
                leaf->setIcon(0, QIcon(leafIcons[nextPageIdx]));
            }
            if (nextPageIdx < pages.size()) {
                leaf->setData(0, Qt::UserRole, nextPageIdx++);
            } else {
                leaf->setData(0, Qt::UserRole, 0);
            }
            if (!firstLeaf) firstLeaf = leaf;
        }
    }

    if (firstLeaf) ui->SidebarTree->setCurrentItem(firstLeaf);
    ui->stackedWidget->setCurrentIndex(0);

    for (QTableWidget *tbl : ui->stackedWidget->findChildren<QTableWidget *>()) {
        if (tbl->horizontalHeader()) {
            tbl->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        }
    }
    for (QTreeWidget *tree : ui->stackedWidget->findChildren<QTreeWidget *>()) {
        if (tree->header()) {
            tree->header()->setDefaultAlignment(Qt::AlignCenter);
        }
    }
}

void MainWindow::selectPageByIndex(int pageIdx) {
    if (pageIdx < 0 || pageIdx >= ui->stackedWidget->count()) return;
    ui->stackedWidget->setCurrentIndex(pageIdx);
    for (int g = 0; g < ui->SidebarTree->topLevelItemCount(); ++g) {
        QTreeWidgetItem *group = ui->SidebarTree->topLevelItem(g);
        for (int c = 0; c < group->childCount(); ++c) {
            QTreeWidgetItem *leaf = group->child(c);
            if (leaf->data(0, Qt::UserRole).toInt() == pageIdx) {
                group->setExpanded(true);
                ui->SidebarTree->setCurrentItem(leaf);
                return;
            }
        }
    }
}

QPixmap MainWindow::buildEmblemPixmap(int sizePx) const {
    const qreal dpr = devicePixelRatioF() > 0 ? devicePixelRatioF() : 1.0;
    const int px = qRound(sizePx * dpr);
    QPixmap out(px, px);
    out.fill(Qt::transparent);

    QPainter painter(&out);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    QPixmap src(QStringLiteral(":/logo.png"));
    if (!src.isNull()) {
        QPainterPath clipPath;
        clipPath.addEllipse(1, 1, px - 2, px - 2);
        painter.setClipPath(clipPath);
        painter.drawPixmap(QRect(1, 1, px - 2, px - 2),
                           src.scaled(px - 2, px - 2, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        painter.setClipping(false);
        painter.setPen(QPen(QColor(QStringLiteral("#1b6d2f")), dpr * 1.2));
        painter.drawEllipse(QRectF(1, 1, px - 2, px - 2));
    } else {
        painter.setBrush(QColor(QStringLiteral("#0d5c2e")));
        painter.setPen(QPen(QColor(QStringLiteral("#facc15")), dpr * 2.0));
        painter.drawEllipse(QRectF(2, 2, px - 4, px - 4));

        painter.setBrush(QColor(QStringLiteral("#dc2626")));
        painter.setPen(Qt::NoPen);
        QPolygonF star;
        const qreal cx = px * 0.5;
        const qreal cy = px * 0.48;
        const qreal rOuter = px * 0.28;
        const qreal rInner = px * 0.11;
        for (int i = 0; i < 10; ++i) {
            const qreal angle = -M_PI_2 + i * M_PI / 5.0;
            const qreal r = (i % 2 == 0) ? rOuter : rInner;
            star << QPointF(cx + r * qCos(angle), cy + r * qSin(angle));
        }
        painter.drawPolygon(star);
    }

    out.setDevicePixelRatio(dpr);
    return out;
}

void MainWindow::onTreeItemClicked(QTreeWidgetItem *item, int column) {
    Q_UNUSED(column);
    if (!item) return;
    const int pageIdx = item->data(0, Qt::UserRole).toInt();
    if (pageIdx >= 0 && pageIdx < ui->stackedWidget->count()) {
        ui->stackedWidget->setCurrentIndex(pageIdx);
    } else {
        item->setExpanded(!item->isExpanded());
    }
}

void MainWindow::onSessionChanged() {
    const auto &repo = Data::MockRepository::instance();
    ui->unitLabel->setText(repo.currentDisplayName());
    ui->dateLabel->setText(QStringLiteral("Ngày %1").arg(repo.currentSystemDate().toString(QStringLiteral("dd/MM/yyyy"))));

    const auto *tk = repo.currentTaiKhoan();
    const auto *qn = repo.currentQuanNhan();
    if (tk && qn) {
        m_statusRightLabel->setText(QStringLiteral("Tài khoản: %1 (%2)").arg(tk->tenDangNhap, qn->hoTen));
    }
}

void MainWindow::onDoiMatKhau() {
    DoiMatKhauDialog dlg(this);
    dlg.exec();
}

void MainWindow::onDangXuat() {
    LoginDialog dlg(this);
    dlg.exec();
}

void MainWindow::onHuongDan() {
    HuongDanDialog dlg(this);
    dlg.exec();
}

void MainWindow::onGioiThieu() {
    GioiThieuDialog dlg(this);
    dlg.exec();
}
