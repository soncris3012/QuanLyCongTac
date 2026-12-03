#pragma once

#include <QDate>
#include <QLabel>
#include <QPixmap>
#include <QWidget>

namespace Ui {

class BannerHeader : public QWidget {
    Q_OBJECT
public:
    explicit BannerHeader(QWidget *parent = nullptr);

    void setUserInfo(const QString &displayName, const QDate &date);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPixmap buildEmblemPixmap(int sizePx) const;

    QLabel *m_logoLabel = nullptr;
    QLabel *m_titleLabel = nullptr;
    QLabel *m_greetingLabel = nullptr;
};

} // namespace Ui
