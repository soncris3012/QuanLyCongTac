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
#include <QMenu>
#include <QStyle>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ui->topMenuBar->setNativeMenuBar(false);

    auto *sysMenu = ui->topMenuBar->addMenu(QStringLiteral("Hệ thống"));
    auto *actSwitch = sysMenu->addAction(QStringLiteral("Chuyển tài khoản..."));
    auto *actChangePass = sysMenu->addAction(QStringLiteral("Đổi mật khẩu"));
    sysMenu->addSeparator();
    auto *actLogout = sysMenu->addAction(QStringLiteral("Đăng xuất"));
    sysMenu->addSeparator();
    auto *actQuit = sysMenu->addAction(QStringLiteral("Thoát"));

    auto *helpMenu = ui->topMenuBar->addMenu(QStringLiteral("Trợ giúp"));
    auto *actGuide = helpMenu->addAction(QStringLiteral("Hướng dẫn nghiệp vụ"));
    helpMenu->addSeparator();
    auto *actAbout = helpMenu->addAction(QStringLiteral("Giới thiệu"));

    ui->mainSplitter->setStretchFactor(0, 0);
    ui->mainSplitter->setStretchFactor(1, 1);
    ui->mainSplitter->setSizes({240, 1080});

    m_statusLeftLabel = new QLabel(QStringLiteral("  Học viện Kỹ thuật quân sự  |  Tiểu đoàn 1"), this);
    m_statusLeftLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: 600; background: transparent;"));
    m_statusRightLabel = new QLabel(this);
    m_statusRightLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: 500; padding-right: 8px; background: transparent;"));
    ui->statusBar->addWidget(m_statusLeftLabel, 1);
    ui->statusBar->addPermanentWidget(m_statusRightLabel);

    buildSidebarAndPages();

    connect(actSwitch, &QAction::triggered, this, &MainWindow::onDangXuat);
    connect(actChangePass, &QAction::triggered, this, &MainWindow::onDoiMatKhau);
    connect(actLogout, &QAction::triggered, this, &MainWindow::onDangXuat);
    connect(actQuit, &QAction::triggered, qApp, &QApplication::quit);
    connect(actGuide, &QAction::triggered, this, &MainWindow::onHuongDan);
    connect(actAbout, &QAction::triggered, this, &MainWindow::onGioiThieu);
    connect(ui->SidebarTree, &QTreeWidget::itemClicked, this, &MainWindow::onTreeItemClicked);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::sessionChanged, this, &MainWindow::onSessionChanged);

    onSessionChanged();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::buildSidebarAndPages() {
    const QIcon dirIcon = style()->standardIcon(QStyle::SP_DirIcon);
    const QIcon fileIcon = style()->standardIcon(QStyle::SP_FileIcon);

    auto addGroup = [this, &dirIcon](const QString &title, bool expanded = false) -> QTreeWidgetItem * {
        auto *g = new QTreeWidgetItem(ui->SidebarTree, {title});
        g->setIcon(0, dirIcon);
        g->setData(0, Qt::UserRole, -1);
        QFont f = g->font(0);
        f.setBold(true);
        g->setFont(0, f);
        g->setExpanded(expanded);
        return g;
    };

    auto addPage = [this, &fileIcon](QTreeWidgetItem *group, const QString &title, QWidget *page) -> QTreeWidgetItem * {
        const int idx = ui->stackedWidget->addWidget(page);
        auto *leaf = new QTreeWidgetItem(group, {title});
        leaf->setIcon(0, fileIcon);
        leaf->setData(0, Qt::UserRole, idx);
        return leaf;
    };

    // 1. Ke hoach
    auto *gKeHoach = addGroup(QStringLiteral("Kế hoạch"), true);
    auto *firstLeaf = addPage(gKeHoach, QStringLiteral("Kế hoạch công tác"), new KeHoachPage(ui->stackedWidget));
    addPage(gKeHoach, QStringLiteral("Công việc"), new CongViecPage(ui->stackedWidget));
    addPage(gKeHoach, QStringLiteral("Mẫu công việc"), new MauCongViecPage(ui->stackedWidget));
    addPage(gKeHoach, QStringLiteral("Lịch định kỳ"), new LichDinhKyPage(ui->stackedWidget));

    // 2. Phan cong
    auto *gPhanCong = addGroup(QStringLiteral("Phân công"));
    addPage(gPhanCong, QStringLiteral("Phân công đơn vị"), new PhanCongDonViPage(ui->stackedWidget));
    addPage(gPhanCong, QStringLiteral("Việc nhỏ & phân công cá nhân"), new ViecNhoCaNhanPage(ui->stackedWidget));
    addPage(gPhanCong, QStringLiteral("Lịch bận quân nhân"), new LichBanPage(ui->stackedWidget));

    // 3. Ho so duyet
    auto *gHoSo = addGroup(QStringLiteral("Hồ sơ duyệt"));
    addPage(gHoSo, QStringLiteral("Hồ sơ đề xuất & phê duyệt"), new HoSoDuyetPage(ui->stackedWidget));

    // 4. Bao cao
    auto *gBaoCao = addGroup(QStringLiteral("Báo cáo"));
    addPage(gBaoCao, QStringLiteral("Báo cáo tập thể"), new BaoCaoTapThePage(ui->stackedWidget));
    addPage(gBaoCao, QStringLiteral("Báo cáo cá nhân"), new BaoCaoCaNhanPage(ui->stackedWidget));

    // 5. Danh gia
    auto *gDanhGia = addGroup(QStringLiteral("Đánh giá"));
    addPage(gDanhGia, QStringLiteral("Đánh giá tập thể"), new DanhGiaTapThePage(ui->stackedWidget));
    addPage(gDanhGia, QStringLiteral("Đánh giá cá nhân"), new DanhGiaCaNhanPage(ui->stackedWidget));

    // 6. To chuc
    auto *gToChuc = addGroup(QStringLiteral("Tổ chức"));
    addPage(gToChuc, QStringLiteral("Đơn vị"), new DonViPage(ui->stackedWidget));
    addPage(gToChuc, QStringLiteral("Quân nhân & quá trình công tác"), new QuanNhanPage(ui->stackedWidget));
    addPage(gToChuc, QStringLiteral("Danh mục (Cấp bậc, Chức vụ, Mức đánh giá)"), new DanhMucPage(ui->stackedWidget));

    // 7. Quan tri
    auto *gQuanTri = addGroup(QStringLiteral("Quản trị"));
    addPage(gQuanTri, QStringLiteral("Tài khoản & phân quyền"), new TaiKhoanPage(ui->stackedWidget));
    addPage(gQuanTri, QStringLiteral("Nhật ký thao tác"), new NhatKyPage(ui->stackedWidget));
    addPage(gQuanTri, QStringLiteral("Lịch sử sao lưu"), new SaoLuuPage(ui->stackedWidget));

    ui->SidebarTree->setCurrentItem(firstLeaf);
    ui->stackedWidget->setCurrentIndex(0);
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
    ui->bannerHeader->setUserInfo(repo.currentDisplayName(), repo.currentSystemDate());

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
