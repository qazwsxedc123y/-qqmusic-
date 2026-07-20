#ifndef QQMUSIC_H
#define QQMUSIC_H
#include "btform.h"
#include "commonpage.h"
#include "volumetool.h"
#include "musiclist.h"
#include "lrcpage.h"
#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include <QGraphicsDropShadowEffect>
#include <QString>
#include <QDebug>
#include <QJsonObject>
#include <QJsonArray>
#include <QDir>
#include <QFileDialog>
#include <QPropertyAnimation>
#include <QSqlDatabase>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSystemTrayIcon>
#include <QMenu>

QT_BEGIN_NAMESPACE
namespace Ui { class QQMusic; }
QT_END_NAMESPACE

class QQMusic : public QWidget
{
    Q_OBJECT
protected:
    // 重写基类QWight类的鼠标单击和鼠标移动事件
    void mousePressEvent(QMouseEvent *event)override;
    void mouseMoveEvent(QMouseEvent *event)override;

public:

    QQMusic(QWidget *parent = nullptr);

    ~QQMusic();

    void initUI();

    // 初始化数据库
    void initSQLite();

    // 由数据库初始化歌曲列表
    void initMusicList();

    // 初始化播放媒体
    void initPlayer();

    // BtForm点击函数，切换界面
    void onBtFormClick(int id);

    // 管理关联信号
    void connectSignalAndSlot();

    // 动画的切换
    void AnimationIdShow(int id);

    // Json串，用于保存信息，并传递用来解析后获取
    QJsonArray randomPiction(QString text);

    // 接受处理commonpage发送来的信号的相应函数，更新musiclist中的islike
    void UpdateMusicListLike(bool isLike, QString musicId);

    // 播放全部
    void onPlayAll(PageType pageType);

    // 从index开始播放全部
    void playAllOfCommonPage(commonpage* commonPage, int index);

    // 播放被双击的歌曲
    void playMusicByIndex(commonpage* page, int index);

    // 播放状态的切换
    void PlayStateChanged();

    // 当前播放音乐发生改变为当前页面的index下标，然更新最近播放的页面歌曲列表
    void currentIndexChanged(int index);

    // 设置是否静音
    void setMusicIsMute(bool isMute);

    // 设置音量大小
    void setMusicVolume(int volume);

    // 歌曲切换时，歌曲时长发生变化
    void durationChanged(qint64 duration);

    // 当前播放时间变化，修改播放条
    void curentDurationChanged(qint64 duration);

    // 播放进度，滑动条滑动，接收musicslider传来的信号，进行修改时间
    void MusicSliderChanged(float value);

    // 播放音乐发生改变，要更新歌曲信息
    void updateMetaData(bool available);

    // 托盘关闭
    void QQMusicQuit();
private slots:
    void on_Volume_clicked();

    void on_AddLocal_clicked();

    void on_Play_clicked();

    void on_PlayUp_clicked();

    void on_PlayDown_clicked();

    void on_PlayMode_clicked();

    void on_Words_clicked();

    void on_Quit_clicked();

    void on_Skin_clicked();

    void on_Min_clicked();

    void on_pushButton1_clicked();

    void on_pushButton2_clicked();

    void on_pushButton3_clicked();

    void on_pushButton4_clicked();

    void on_pushButton5_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_7_clicked();

    void on_pushButton_8_clicked();
private:
    Ui::QQMusic *ui;
    QPoint dragPosition;
    // 音量调节窗口
    VolumeTool* volumeTool;

    // 存放本地音乐列表  --  所有歌曲列表
    MusicList musicList;

    // 播放器相关
    QMediaPlayer* player;

    // 播放器设置媒体列表
    QMediaPlaylist* playList;

    // 记录当前播放媒体元所属页面
    commonpage* currentPage;

    // 记录当前正在播放歌曲在媒体列表中的索引
    int currentIndex;

    // 当前播放歌曲的总时长
    quint64 totalDuration;

    // 歌词界面
    LrcPage* lrcPage;

    // 歌词界面动画 -- 优化
    QPropertyAnimation* lrcAnimation;

    // 数据库
    QSqlDatabase sqlite;

    // 鼠标是否在btform上拖拽
    bool isDrag;

    // 当前背景 白天/黑夜
    bool backgroundIsNight;

    // 歌单所处页
    int curHallPage;
};
#endif // QQMUSIC_H

