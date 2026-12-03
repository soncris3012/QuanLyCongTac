#pragma once

#include "models/DomainModels.h"

#include <QDialog>
#include <optional>

namespace Ui {
class KeHoachDialog;
class CongViecDialog;
class MauCongViecDialog;
class LichDinhKyDialog;
class SinhLichDialog;
class TrinhHoSoDialog;
}

class KeHoachDialog : public QDialog {
    Q_OBJECT
public:
    explicit KeHoachDialog(std::optional<Domain::KeHoach> editItem = std::nullopt, QWidget *parent = nullptr);
    ~KeHoachDialog() override;

private slots:
    void onAccept();
    void refreshTrienKhaiCombo();

private:
    Ui::KeHoachDialog *ui = nullptr;
    std::optional<Domain::KeHoach> m_editItem;
};

class CongViecDialog : public QDialog {
    Q_OBJECT
public:
    explicit CongViecDialog(std::optional<Domain::CongViec> editItem = std::nullopt,
                            std::optional<int> defaultKeHoachId = std::nullopt,
                            QWidget *parent = nullptr);
    ~CongViecDialog() override;

private slots:
    void onLoaiChanged();
    void onAccept();

private:
    Ui::CongViecDialog *ui = nullptr;
    std::optional<Domain::CongViec> m_editItem;
};

class MauCongViecDialog : public QDialog {
    Q_OBJECT
public:
    explicit MauCongViecDialog(std::optional<Domain::MauCongViec> editItem = std::nullopt, QWidget *parent = nullptr);
    ~MauCongViecDialog() override;

private slots:
    void onAccept();

private:
    Ui::MauCongViecDialog *ui = nullptr;
    std::optional<Domain::MauCongViec> m_editItem;
};

class LichDinhKyDialog : public QDialog {
    Q_OBJECT
public:
    explicit LichDinhKyDialog(std::optional<Domain::LichDinhKy> editItem = std::nullopt, QWidget *parent = nullptr);
    ~LichDinhKyDialog() override;

private slots:
    void onAccept();

private:
    Ui::LichDinhKyDialog *ui = nullptr;
    std::optional<Domain::LichDinhKy> m_editItem;
};

class SinhLichDialog : public QDialog {
    Q_OBJECT
public:
    explicit SinhLichDialog(QWidget *parent = nullptr);
    ~SinhLichDialog() override;

private slots:
    void onAccept();

private:
    Ui::SinhLichDialog *ui = nullptr;
};

class TrinhHoSoDialog : public QDialog {
    Q_OBJECT
public:
    TrinhHoSoDialog(std::optional<int> maKeHoach, std::optional<int> maCongViec, QWidget *parent = nullptr);
    ~TrinhHoSoDialog() override;

private slots:
    void onAccept();

private:
    Ui::TrinhHoSoDialog *ui = nullptr;
    std::optional<int> m_maKeHoach;
    std::optional<int> m_maCongViec;
};
