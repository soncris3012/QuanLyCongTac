#pragma once

#include "models/DomainModels.h"

#include <QDialog>
#include <optional>

namespace Ui {
class PhanCongDonViDialog;
class ViecNhoDialog;
class PhanCongCaNhanDialog;
class LichBanDialog;
class XuLyHoSoDialog;
class BaoCaoTapTheDialog;
class ThamGiaThucTeDialog;
class NhanXetCaNhanDialog;
class BaoCaoCaNhanDialog;
class DanhGiaDialog;
}

class PhanCongDonViDialog : public QDialog {
    Q_OBJECT
public:
    explicit PhanCongDonViDialog(int defaultCongViecId = 0,
                                 std::optional<Domain::PhanCongDonVi> editItem = std::nullopt,
                                 QWidget *parent = nullptr);
    ~PhanCongDonViDialog() override;

private slots:
    void onAccept();

private:
    Ui::PhanCongDonViDialog *ui = nullptr;
    std::optional<Domain::PhanCongDonVi> m_editItem;
};

class ViecNhoDialog : public QDialog {
    Q_OBJECT
public:
    explicit ViecNhoDialog(int defaultCongViecId = 0, int defaultDonViId = 0, QWidget *parent = nullptr);
    ~ViecNhoDialog() override;

private slots:
    void onAssignmentChanged();
    void onAccept();

private:
    Ui::ViecNhoDialog *ui = nullptr;
};

class PhanCongCaNhanDialog : public QDialog {
    Q_OBJECT
public:
    explicit PhanCongCaNhanDialog(int maViecNho, QWidget *parent = nullptr);
    ~PhanCongCaNhanDialog() override;

private slots:
    void updateConflictBanner();
    void onFilterPersonnel(const QString &keyword);
    void onAccept();

private:
    Ui::PhanCongCaNhanDialog *ui = nullptr;
    int m_maViecNho = 0;
};

class LichBanDialog : public QDialog {
    Q_OBJECT
public:
    explicit LichBanDialog(int defaultQuanNhanId = 0, QWidget *parent = nullptr);
    ~LichBanDialog() override;

private slots:
    void onFilterPersonnel(const QString &keyword);
    void onAccept();

private:
    Ui::LichBanDialog *ui = nullptr;
};

class XuLyHoSoDialog : public QDialog {
    Q_OBJECT
public:
    explicit XuLyHoSoDialog(qint64 maHoSo, const QString &defaultAction = QString(), QWidget *parent = nullptr);
    ~XuLyHoSoDialog() override;

private slots:
    void onActionChanged();
    void onAccept();

private:
    Ui::XuLyHoSoDialog *ui = nullptr;
    qint64 m_maHoSo = 0;
    int m_maDonViXuLy = 0;
    std::optional<int> m_maDonViCha;
};

class BaoCaoTapTheDialog : public QDialog {
    Q_OBJECT
public:
    BaoCaoTapTheDialog(int maCongViec, int maDonVi, QWidget *parent = nullptr);
    ~BaoCaoTapTheDialog() override;

private slots:
    void onKetQuaChanged();
    void onAccept();

private:
    Ui::BaoCaoTapTheDialog *ui = nullptr;
    int m_maCongViec = 0;
    int m_maDonVi = 0;
};

class ThamGiaThucTeDialog : public QDialog {
    Q_OBJECT
public:
    explicit ThamGiaThucTeDialog(qint64 maBaoCao, QWidget *parent = nullptr);
    ~ThamGiaThucTeDialog() override;

private slots:
    void onFilterPersonnel(const QString &keyword);
    void onTrangThaiChanged();
    void onAccept();

private:
    Ui::ThamGiaThucTeDialog *ui = nullptr;
    qint64 m_maBaoCao = 0;
};

class NhanXetCaNhanDialog : public QDialog {
    Q_OBJECT
public:
    explicit NhanXetCaNhanDialog(qint64 maBaoCao, QWidget *parent = nullptr);
    ~NhanXetCaNhanDialog() override;

private slots:
    void onAccept();

private:
    Ui::NhanXetCaNhanDialog *ui = nullptr;
    qint64 m_maBaoCao = 0;
};

class BaoCaoCaNhanDialog : public QDialog {
    Q_OBJECT
public:
    BaoCaoCaNhanDialog(int maViecNho, int maQuanNhan, QWidget *parent = nullptr);
    ~BaoCaoCaNhanDialog() override;

private slots:
    void onKetQuaChanged();
    void onAccept();

private:
    Ui::BaoCaoCaNhanDialog *ui = nullptr;
    int m_maViecNho = 0;
    int m_maQuanNhan = 0;
};

class DanhGiaDialog : public QDialog {
    Q_OBJECT
public:
    enum TargetKind { TapThe, CaNhan };

    DanhGiaDialog(TargetKind kind, qint64 maBaoCao, QWidget *parent = nullptr);
    ~DanhGiaDialog() override;

private slots:
    void updateModeStates();
    void onAccept();

private:
    Ui::DanhGiaDialog *ui = nullptr;
    TargetKind m_kind;
    qint64 m_maBaoCao = 0;
    QString m_cheDo;
};
