#include "ui/MainWindow.h"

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
#include <QMenuBar>
#include <QSplitter>
#include <QStatusBar>
#include <QStyle>
#include <QVBoxLayout>

namespace Ui {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Quản lý công tác - Tiểu đoàn 1, Học viện Kỹ thuật quân sự"));
    resize(1340, 820);
    setMinimumSize(1040, 640);

    auto *central = new QWidget(this);
    setCentralWidget(central);
    auto *rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // 1. Top Banner (cao 48px)
    m_banner = new BannerHeader(central);
    rootLayout->addWidget(m_banner);

    // 2. Menu Bar nam ngay ben duoi Banner xanh la
    auto *menuBar = new QMenuBar(central);
    menuBar->setNativeMenuBar(false);
    menuBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    auto *sysMenu = menuBar->addMenu(QStringLiteral("Hệ thống"));
    auto *actSwitch = sysMenu->addAction(QStringLiteral("Chuyển tài khoản..."));
    auto *actChangePass = sysMenu->addAction(QStringLiteral("Đổi mật khẩu"));
    sysMenu->addSeparator();
    auto *actLogout = sysMenu->addAction(QStringLiteral("Đăng xuất"));
    sysMenu->addSeparator();
    auto *actQuit = sysMenu->addAction(QStringLiteral("Thoát"));

    auto *helpMenu = menuBar->addMenu(QStringLiteral("Trợ giúp"));
    auto *actGuide = helpMenu->addAction(QStringLiteral("Hướng dẫn nghiệp vụ"));
    helpMenu->addSeparator();
    auto *actAbout = helpMenu->addAction(QStringLiteral("Giới thiệu"));

    rootLayout->addWidget(menuBar);

    // 3. Than chinh: QSplitter ngang (Sidebar trai + Vung noi dung phai)
    auto *bodyWrapper = new QWidget(central);
    auto *bodyLayout = new QHBoxLayout(bodyWrapper);
    bodyLayout->setContentsMargins(6, 6, 6, 6);
    bodyLayout->setSpacing(0);

    auto *mainSplitter = new QSplitter(Qt::Horizontal, bodyWrapper);
    mainSplitter->setHandleWidth(5);

    m_sidebarTree = new QTreeWidget(mainSplitter);
    m_sidebarTree->setObjectName(QStringLiteral("SidebarTree"));
    m_sidebarTree->setHeaderHidden(true);
    m_sidebarTree->setMinimumWidth(220);
    m_sidebarTree->setMaximumWidth(320);
    m_sidebarTree->setIndentation(16);
    m_sidebarTree->setAnimated(true);

    m_stacked = new QStackedWidget(mainSplitter);

    mainSplitter->addWidget(m_sidebarTree);
    mainSplitter->addWidget(m_stacked);
    mainSplitter->setStretchFactor(0, 0);
    mainSplitter->setStretchFactor(1, 1);
    mainSplitter->setSizes({240, 1080});

    bodyLayout->addWidget(mainSplitter);
    rootLayout->addWidget(bodyWrapper, 1);

    // 4. Status Bar duoi cung
    auto *sb = statusBar();
    sb->setSizeGripEnabled(false);
    m_statusLeftLabel = new QLabel(QStringLiteral("  Học viện Kỹ thuật quân sự  |  Tiểu đoàn 1"), this);
    m_statusLeftLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: 600; background: transparent;"));
    m_statusRightLabel = new QLabel(this);
    m_statusRightLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: 500; padding-right: 8px; background: transparent;"));
    sb->addWidget(m_statusLeftLabel, 1);
    sb->addPermanentWidget(m_statusRightLabel);

    buildSidebarAndPages();

    connect(actSwitch, &QAction::triggered, this, &MainWindow::onDangXuat);
    connect(actChangePass, &QAction::triggered, this, &MainWindow::onDoiMatKhau);
    connect(actLogout, &QAction::triggered, this, &MainWindow::onDangXuat);
    connect(actQuit, &QAction::triggered, qApp, &QApplication::quit);
    connect(actGuide, &QAction::triggered, this, &MainWindow::onHuongDan);
    connect(actAbout, &QAction::triggered, this, &MainWindow::onGioiThieu);
    connect(m_sidebarTree, &QTreeWidget::itemClicked, this, &MainWindow::onTreeItemClicked);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::sessionChanged, this, &MainWindow::onSessionChanged);

    onSessionChanged();
}

void MainWindow::buildSidebarAndPages() {
    const QIcon dirIcon = style()->standardIcon(QStyle::SP_DirIcon);
    const QIcon fileIcon = style()->standardIcon(QStyle::SP_FileIcon);

    auto addGroup = [this, &dirIcon](const QString &title, bool expanded = false) -> QTreeWidgetItem * {
        auto *g = new QTreeWidgetItem(m_sidebarTree, {title});
        g->setIcon(0, dirIcon);
        g->setData(0, Qt::UserRole, -1);
        QFont f = g->font(0);
        f.setBold(true);
        g->setFont(0, f);
        g->setExpanded(expanded);
        return g;
    };

    auto addPage = [this, &fileIcon](QTreeWidgetItem *group, const QString &title, QWidget *page) -> QTreeWidgetItem * {
        const int idx = m_stacked->addWidget(page);
        auto *leaf = new QTreeWidgetItem(group, {title});
        leaf->setIcon(0, fileIcon);
        leaf->setData(0, Qt::UserRole, idx);
        return leaf;
    };

    // 1. Ke hoach (mo rong mac dinh nhu anh mau)
    auto *gKeHoach = addGroup(QStringLiteral("Kế hoạch"), true);
    auto *firstLeaf = addPage(gKeHoach, QStringLiteral("Kế hoạch công tác"), new KeHoachPage(m_stacked));
    addPage(gKeHoach, QStringLiteral("Công việc"), new CongViecPage(m_stacked));
    addPage(gKeHoach, QStringLiteral("Mẫu công việc"), new MauCongViecPage(m_stacked));
    addPage(gKeHoach, QStringLiteral("Lịch định kỳ"), new LichDinhKyPage(m_stacked));

    // 2. Phan cong
    auto *gPhanCong = addGroup(QStringLiteral("Phân công"));
    addPage(gPhanCong, QStringLiteral("Phân công đơn vị"), new PhanCongDonViPage(m_stacked));
    addPage(gPhanCong, QStringLiteral("Việc nhỏ & phân công cá nhân"), new ViecNhoCaNhanPage(m_stacked));
    addPage(gPhanCong, QStringLiteral("Lịch bận quân nhân"), new LichBanPage(m_stacked));

    // 3. Ho so duyet
    auto *gHoSo = addGroup(QStringLiteral("Hồ sơ duyệt"));
    addPage(gHoSo, QStringLiteral("Hồ sơ đề xuất & phê duyệt"), new HoSoDuyetPage(m_stacked));

    // 4. Bao cao
    auto *gBaoCao = addGroup(QStringLiteral("Báo cáo"));
    addPage(gBaoCao, QStringLiteral("Báo cáo tập thể"), new BaoCaoTapThePage(m_stacked));
    addPage(gBaoCao, QStringLiteral("Báo cáo cá nhân"), new BaoCaoCaNhanPage(m_stacked));

    // 5. Danh gia
    auto *gDanhGia = addGroup(QStringLiteral("Đánh giá"));
    addPage(gDanhGia, QStringLiteral("Đánh giá tập thể"), new DanhGiaTapThePage(m_stacked));
    addPage(gDanhGia, QStringLiteral("Đánh giá cá nhân"), new DanhGiaCaNhanPage(m_stacked));

    // 6. To chuc
    auto *gToChuc = addGroup(QStringLiteral("Tổ chức"));
    addPage(gToChuc, QStringLiteral("Đơn vị"), new DonViPage(m_stacked));
    addPage(gToChuc, QStringLiteral("Quân nhân & quá trình công tác"), new QuanNhanPage(m_stacked));
    addPage(gToChuc, QStringLiteral("Danh mục (Cấp bậc, Chức vụ, Mức đánh giá)"), new DanhMucPage(m_stacked));

    // 7. Quan tri
    auto *gQuanTri = addGroup(QStringLiteral("Quản trị"));
    addPage(gQuanTri, QStringLiteral("Tài khoản & phân quyền"), new TaiKhoanPage(m_stacked));
    addPage(gQuanTri, QStringLiteral("Nhật ký thao tác"), new NhatKyPage(m_stacked));
    addPage(gQuanTri, QStringLiteral("Lịch sử sao lưu"), new SaoLuuPage(m_stacked));

    m_sidebarTree->setCurrentItem(firstLeaf);
    m_stacked->setCurrentIndex(0);
}

void MainWindow::onTreeItemClicked(QTreeWidgetItem *item, int column) {
    Q_UNUSED(column);
    if (!item) return;
    const int pageIdx = item->data(0, Qt::UserRole).toInt();
    if (pageIdx >= 0 && pageIdx < m_stacked->count()) {
        m_stacked->setCurrentIndex(pageIdx);
    } else {
        item->setExpanded(!item->isExpanded());
    }
}

void MainWindow::onSessionChanged() {
    const auto &repo = Data::MockRepository::instance();
    m_banner->setUserInfo(repo.currentDisplayName(), repo.currentSystemDate());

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

} // namespace Ui
