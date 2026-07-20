#ifndef VOLUMETOOL_H
#define VOLUMETOOL_H

#include <QWidget>
#include <QGraphicsDropShadowEffect>

namespace Ui {
class VolumeTool;
}

class VolumeTool : public QWidget
{
    Q_OBJECT

public:
    explicit VolumeTool(QWidget *parent = nullptr);
    ~VolumeTool();

    // 事件过滤器
    bool eventFilter(QObject* object, QEvent* event);

    // 根据点击位置，计算并设置音量大小
    void calcVolume();
signals:
    // 静音设置
    void setIsMute(bool);

    // 设置音量大小
    void setMusicVolume(int volume);
private slots:
    // 由于volumetool内不具媒体播放控制
    // 所以所有操作都是发送信号，让qqmusic接收处理
    void on_SilenceBtn_clicked();

private:
    Ui::VolumeTool *ui;
    bool isMuted;        // 是否静音
    int volumeRatio;     // 音量大小
};

#endif // VOLUMETOOL_H
