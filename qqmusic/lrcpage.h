#ifndef LRCPAGE_H
#define LRCPAGE_H

#include <QWidget>
#include <QPropertyAnimation>
#include <QFile>
#include <QDebug>

namespace Ui {
class LrcPage;
}

// LRC行歌词结构
struct LrcWordLine
{
    LrcWordLine(qint64 lrcTime, QString lrcText)
    {
        this->lrcTime = lrcTime;
        this->lrcText = lrcText;
    }
    // 每行歌曲对应一个时间段
    qint64 lrcTime;
    QString lrcText;
};

class LrcPage : public QWidget
{
    Q_OBJECT

public:
    explicit LrcPage(QWidget *parent = nullptr);
    ~LrcPage();

    // 根据传的lrc路径解析获取歌词信息
    bool parseLrc(const QString& lrcPath);

    // 由时间获取对应歌词
    int getLrcWordLineIndexByTime(qint64 time);

    // 获取歌词通过下标
    QString getLrcWordByIndex(int index);

    // 显示歌词
    void showLrcPageLineWord(qint64 time);

    // 设置歌手与歌名
    void setLrcMusicName(QString musicName);
    void setLrcMusicSinger(QString musicSinger);
private slots:
    void on_hideBtn_clicked();

private:
    Ui::LrcPage *ui;

    // 动画 - 优化
    QPropertyAnimation* lrcAnimation;

    // 存储当前播放歌曲的歌曲信息
    QVector<LrcWordLine> lrcLines;
};

#endif // LRCPAGE_H
