#ifndef MUSICSLIDER_H
#define MUSICSLIDER_H

#include <QWidget>
#include <QMouseEvent>
#include <QDebug>

namespace Ui {
class MusicSlider;
}

class MusicSlider : public QWidget
{
    Q_OBJECT

public:
    explicit MusicSlider(QWidget *parent = nullptr);
    ~MusicSlider();

    void setSlider(float ratio);
protected:
    void mouseMoveEvent(QMouseEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);

    void moveSilder();
signals:
    //  修改时间，让qqmusic接收信号，修改
    void setMusicSliderPositon(float ratio);

private:
    Ui::MusicSlider *ui;

    int currentPos;        // 当前滑动条位置
    int maxWidth;          // outLine最大宽度
};

#endif // MUSICSLIDER_H
