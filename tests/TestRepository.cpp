#include "data/MockRepository.h"

#include <QCoreApplication>
#include <cassert>
#include <iostream>

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    auto &repo = Data::MockRepository::instance();

    // 1. Cay don vi 3 tang (37 don vi) va 401 hoc vien + 7 can bo
    assert(repo.donVis().size() == 37);
    assert(repo.quanNhans().size() == 408);
    assert(repo.demQuanSoDonVi(repo.findDonViByKyHieu(QStringLiteral("c157"))->maDonVi, true) == 80);
    assert(repo.demQuanSoDonVi(repo.findDonViByKyHieu(QStringLiteral("c158"))->maDonVi, true) == 71);
    assert(repo.demQuanSoDonVi(repo.findDonViByKyHieu(QStringLiteral("c159"))->maDonVi, true) == 74);
    assert(repo.demQuanSoDonVi(repo.findDonViByKyHieu(QStringLiteral("c160"))->maDonVi, true) == 90);
    assert(repo.demQuanSoDonVi(repo.findDonViByKyHieu(QStringLiteral("cCLC"))->maDonVi, true) == 91);

    // 2. Rang buoc BatDau < KetThuc & dong bang sau khi trinh ho so
    Domain::KeHoach badKh;
    badKh.soKeHoach = QStringLiteral("KH-TEST-BAD");
    badKh.tenKeHoach = QStringLiteral("Test thoi gian");
    badKh.maDonViLap = 1;
    badKh.batDau = QDateTime(QDate(2026, 12, 12), QTime(10, 0));
    badKh.ketThuc = QDateTime(QDate(2026, 12, 11), QTime(10, 0));
    assert(!repo.themKeHoach(badKh).ok);

    assert(repo.isKeHoachFrozen(1));
    assert(!repo.xoaKeHoach(1).ok);

    // 3. Chi cong viec DOTXUAT moi trinh ho so doc lap
    assert(!repo.trinhHoSo(std::nullopt, 1, 1).ok);

    // 4. Phan cong don vi phai co CHUTRI truoc PHOIHOP
    Domain::CongViec dx;
    dx.soCongViec = QStringLiteral("CV-TEST-DX");
    dx.tenCongViec = QStringLiteral("Cong viec dot xuat kiem thu");
    dx.loai = QStringLiteral("DOTXUAT");
    dx.maDonViQuanLy = 1;
    dx.cheDoDanhGia = QStringLiteral("CHATLUONG");
    dx.batDau = QDateTime(QDate(2026, 12, 14), QTime(8, 0));
    dx.ketThuc = QDateTime(QDate(2026, 12, 14), QTime(11, 0));
    const auto dxRes = repo.themCongViec(dx);
    assert(dxRes.ok);
    const int dxId = static_cast<int>(dxRes.createdId);

    assert(repo.trinhHoSo(std::nullopt, dxId, 1).ok);
    const auto *hs = repo.findHoSoForCongViec(dxId);
    assert(hs != nullptr);
    assert(repo.xuLyHoSo(hs->maHoSo, 1, QStringLiteral("DUYET"), std::nullopt, QStringLiteral("Duyet")).ok);

    assert(!repo.phanCongDonVi(dxId, 2, QStringLiteral("PHOIHOP"), QStringLiteral("Noi dung"), std::nullopt).ok);
    assert(!repo.phanCongDonVi(dxId, 2, QStringLiteral("CHUTRI"), QStringLiteral("   "), std::nullopt).ok);
    assert(repo.phanCongDonVi(dxId, 2, QStringLiteral("CHUTRI"), QStringLiteral("Chu tri kiem thu"), std::nullopt).ok);
    assert(repo.phanCongDonVi(dxId, 3, QStringLiteral("PHOIHOP"), QStringLiteral("Phoi hop kiem thu"), std::nullopt).ok);

    // 5. Xung dot lich ban CUNG chan tuyet doi, MEM hoi xac nhan
    int qnCung = 0, qnMem = 0;
    for (const auto &q : repo.quanNhans()) {
        if (q.soHieu == QStringLiteral("HV-255")) qnCung = q.maQuanNhan;
        if (q.soHieu == QStringLiteral("HV-271")) qnMem = q.maQuanNhan;
    }
    assert(qnCung > 0 && qnMem > 0);
    const auto rCung = repo.phanCongCaNhan(1, qnCung, true);
    assert(!rCung.ok && !rCung.requiresSoftConflictConfirm);

    const auto rMem1 = repo.phanCongCaNhan(1, qnMem, false);
    assert(!rMem1.ok && rMem1.requiresSoftConflictConfirm);
    assert(repo.phanCongCaNhan(1, qnMem, true).ok);

    // 6. Sinh lich dinh ky idempotent
    int created1 = 0, created2 = 0;
    assert(repo.sinhCongViecDinhKy(QDate(2026, 12, 10), QDate(2026, 12, 20), std::nullopt, true, created1).ok);
    assert(created1 > 0);
    assert(repo.sinhCongViecDinhKy(QDate(2026, 12, 10), QDate(2026, 12, 20), std::nullopt, true, created2).ok);
    assert(created2 == 0);

    // 7. Danh gia CHATLUONG bat buoc co MaMuc, Khong hoan thanh bat buoc co LyDo
    assert(!repo.danhGiaTapThe(1, 1, true, std::nullopt, QString(), QStringLiteral("NX")).ok);
    assert(!repo.danhGiaTapThe(1, 1, false, 1, QString(), QStringLiteral("NX")).ok);
    assert(!repo.danhGiaTapThe(1, 1, false, std::nullopt, QStringLiteral("  "), QStringLiteral("NX")).ok);
    assert(repo.danhGiaTapThe(1, 1, true, 1, QString(), QStringLiteral("Dat yeu cau")).ok);

    std::cout << "TestRepository passed (37 units, 408 personnel, recurring=" << created1 << ").\n";
    return 0;
}
