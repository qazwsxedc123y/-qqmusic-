#include "musicslider.h"
#include "ui_musicslider.h"

MusicSlider::MusicSlider(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MusicSlider)
{
    ui->setupUi(this);

    currentPos = 0;
    maxWidth = this->width();
    moveSilder();
}

MusicSlider::~MusicSlider()
{
    delete ui;
}

void MusicSlider::setSlider(float ratio)
{
    currentPos = maxWidth * ratio;
    moveSilder();
}

void MusicSlider::mouseMoveEvent(QMouseEvent *event)
{
    QRect SliderRect = QRect(0, 0, geometry().width(), geometry().height());

    if(!SliderRect.contains(event->pos()))
    {
        qDebug()<<SliderRect<<"-"<<event->pos() << "鼠标超出范围";
        return;
    }

    if(event->buttons() == Qt::LeftButton)
    {
        currentPos = event->pos().x();
        if(currentPos < 0)
        {
            currentPos = 0;
        }
        if(currentPos > maxWidth)
        {
            currentPos = maxWidth;
        }
        moveSilder();
    }
}

void MusicSlider::mousePressEvent(QMouseEvent *event)
{
    currentPos = event->pos().x();
    moveSilder();
}

void MusicSlider::mouseReleaseEvent(QMouseEvent *event)
{
    currentPos = event->pos().x();
    moveSilder();

    // 发送信号
    emit setMusicSliderPositon((float)currentPos / (float)maxWidth);
}

void MusicSlider::moveSilder()
{
    ui->outLine->setGeometry(ui->outLine->x(), ui->outLine->y(), currentPos, ui->outLine->height());
}
