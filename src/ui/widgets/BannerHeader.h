#pragma once

#include <QDate>
#include <QPixmap>
#include <QWidget>

namespace Ui {
class BannerHeader;
}

class BannerHeader : public QWidget {
    Q_OBJECT
public:
    explicit BannerHeader(QWidget *parent = nullptr);
    ~BannerHeader() override;

    void setUserInfo(const QString &displayName, const QDate &date);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPixmap buildEmblemPixmap(int sizePx) const;

    Ui::BannerHeader *ui = nullptr;
};
