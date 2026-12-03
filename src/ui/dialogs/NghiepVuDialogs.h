#pragma once

#include "models/DomainModels.h"

#include <QComboBox>
#include <QDateTimeEdit>
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <optional>

namespace Ui {

class PhanCongDonViDialog : public QDialog {
    Q_OBJECT
public:
    explicit PhanCongDonViDialog(int defaultCongViecId = 0,
                                 std::optional<Domain::PhanCongDonVi> editItem = std::nullopt,
                                 QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    std::optional<Domain::PhanCongDonVi> m_editItem;
    QComboBox *m_congViecCombo = nullptr;
    QComboBox *m_donViNhanCombo = nullptr;
    QComboBox *m_vaiTroCombo = nullptr;
    QComboBox *m_nguoiPhuTrachCombo = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
};

class ViecNhoDialog : public QDialog {
    Q_OBJECT
public:
    explicit ViecNhoDialog(int defaultCongViecId = 0, int defaultDonViId = 0, QWidget *parent = nullptr);

private slots:
    void onAssignmentChanged();
    void onAccept();

private:
    QComboBox *m_assignCombo = nullptr;
    QComboBox *m_chaCombo = nullptr;
    QLineEdit *m_tenEdit = nullptr;
    QDateTimeEdit *m_batDauEdit = nullptr;
    QDateTimeEdit *m_ketThucEdit = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
};

class PhanCongCaNhanDialog : public QDialog {
    Q_OBJECT
public:
    explicit PhanCongCaNhanDialog(int maViecNho, QWidget *parent = nullptr);

private slots:
    void updateConflictBanner();
    void onFilterPersonnel(const QString &keyword);
    void onAccept();

private:
    int m_maViecNho = 0;
    QLineEdit *m_searchEdit = nullptr;
    QComboBox *m_quanNhanCombo = nullptr;
    QLabel *m_conflictLabel = nullptr;
};

class LichBanDialog : public QDialog {
    Q_OBJECT
public:
    explicit LichBanDialog(int defaultQuanNhanId = 0, QWidget *parent = nullptr);

private slots:
    void onFilterPersonnel(const QString &keyword);
    void onAccept();

private:
    QLineEdit *m_searchEdit = nullptr;
    QComboBox *m_quanNhanCombo = nullptr;
    QComboBox *m_loaiCombo = nullptr;
    QDateTimeEdit *m_batDauEdit = nullptr;
    QDateTimeEdit *m_ketThucEdit = nullptr;
    QPlainTextEdit *m_lyDoEdit = nullptr;
};

class XuLyHoSoDialog : public QDialog {
    Q_OBJECT
public:
    explicit XuLyHoSoDialog(qint64 maHoSo, const QString &defaultAction = QString(), QWidget *parent = nullptr);

private slots:
    void onActionChanged();
    void onAccept();

private:
    qint64 m_maHoSo = 0;
    int m_maDonViXuLy = 0;
    std::optional<int> m_maDonViCha;
    QComboBox *m_hanhDongCombo = nullptr;
    QLabel *m_dvNhanLabel = nullptr;
    QPlainTextEdit *m_yKienEdit = nullptr;
};

class BaoCaoTapTheDialog : public QDialog {
    Q_OBJECT
public:
    BaoCaoTapTheDialog(int maCongViec, int maDonVi, QWidget *parent = nullptr);

private slots:
    void onKetQuaChanged();
    void onAccept();

private:
    int m_maCongViec = 0;
    int m_maDonVi = 0;
    QDateTimeEdit *m_thucTeEdit = nullptr;
    QComboBox *m_ketQuaCombo = nullptr;
    QLineEdit *m_lyDoEdit = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
};

class ThamGiaThucTeDialog : public QDialog {
    Q_OBJECT
public:
    explicit ThamGiaThucTeDialog(qint64 maBaoCao, QWidget *parent = nullptr);

private slots:
    void onFilterPersonnel(const QString &keyword);
    void onTrangThaiChanged();
    void onAccept();

private:
    qint64 m_maBaoCao = 0;
    QLineEdit *m_searchEdit = nullptr;
    QComboBox *m_quanNhanCombo = nullptr;
    QComboBox *m_trangThaiCombo = nullptr;
    QLineEdit *m_lyDoEdit = nullptr;
};

class NhanXetCaNhanDialog : public QDialog {
    Q_OBJECT
public:
    explicit NhanXetCaNhanDialog(qint64 maBaoCao, QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    qint64 m_maBaoCao = 0;
    QComboBox *m_quanNhanCombo = nullptr;
    QComboBox *m_loaiCombo = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
};

class BaoCaoCaNhanDialog : public QDialog {
    Q_OBJECT
public:
    BaoCaoCaNhanDialog(int maViecNho, int maQuanNhan, QWidget *parent = nullptr);

private slots:
    void onKetQuaChanged();
    void onAccept();

private:
    int m_maViecNho = 0;
    int m_maQuanNhan = 0;
    QDateTimeEdit *m_thucTeEdit = nullptr;
    QComboBox *m_ketQuaCombo = nullptr;
    QLineEdit *m_lyDoEdit = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
};

class DanhGiaDialog : public QDialog {
    Q_OBJECT
public:
    enum TargetKind { TapThe, CaNhan };

    DanhGiaDialog(TargetKind kind, qint64 maBaoCao, QWidget *parent = nullptr);

private slots:
    void updateModeStates();
    void onAccept();

private:
    TargetKind m_kind;
    qint64 m_maBaoCao = 0;
    QString m_cheDo;
    QComboBox *m_dvDanhGiaCombo = nullptr;
    QRadioButton *m_htRadio = nullptr;
    QRadioButton *m_khtRadio = nullptr;
    QComboBox *m_mucCombo = nullptr;
    QLineEdit *m_lyDoEdit = nullptr;
    QPlainTextEdit *m_nhanXetEdit = nullptr;
};

} // namespace Ui
