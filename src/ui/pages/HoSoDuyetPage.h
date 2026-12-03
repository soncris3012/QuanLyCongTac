#pragma once

#include <QWidget>

namespace Ui {
class HoSoDuyetPage;
}

class HoSoDuyetPage : public QWidget {
    Q_OBJECT
public:
    explicit HoSoDuyetPage(QWidget *parent = nullptr);
    ~HoSoDuyetPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void updateActionButtons();
    void onAction(const QString &actionCode);

private:
    Ui::HoSoDuyetPage *ui = nullptr;
};
