#include "lrcpage.h"
#include "ui_lrcpage.h"

LrcPage::LrcPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LrcPage)
{
    ui->setupUi(this);

    // 设置窗口无标题栏
    setWindowFlag(Qt::FramelessWindowHint);

    lrcAnimation = new QPropertyAnimation(this, "geometry", this);
    lrcAnimation->setDuration(500);
    lrcAnimation->setStartValue(QRect(10, 10, width(), height()));
    lrcAnimation->setEndValue(QRect(10, 10+height(), width(), height()));

    // 当动画结束之后，窗口需要隐藏起来
    connect(lrcAnimation, &QPropertyAnimation::finished, this, [=]{ hide(); });
}

LrcPage::~LrcPage()
{
    delete ui;
}

bool LrcPage::parseLrc(const QString &lrcPath)
{
    // 打开文件
    QFile file(lrcPath);
    if(!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "打开lrc文件:" << lrcPath << "失败";
        return false;
    }

    // 清空上一首lrc歌词
    lrcLines.clear();

    // 解析
    while(!file.atEnd())
    {
        QString lrcLineWord = file.readLine(1024);

        // lrcLineWord结构：[时间]歌词
        int start = 0, end = 0;
        end = lrcLineWord.indexOf(']', start);
        QString lrcTime = lrcLineWord.mid(start, end - start + 1);
        QString lrcWord = lrcLineWord.mid(end + 1, lrcLineWord.size() - end - 1);

        qint64 time = 0;

        // 解析分
        start = 1;
        end = lrcTime.indexOf(':', start);
        time += lrcTime.mid(start, end - start).toInt() * 60 * 1000;

        // 解析秒
        start = end + 1;
        end = lrcTime.indexOf('.', start);
        time += lrcTime.mid(start, end - start).toInt() * 1000;

        // 解析毫秒
        start = end + 1;
        end = lrcTime.indexOf('.', start);
        time += lrcTime.mid(start, end - start).toInt();

        lrcLines.push_back(LrcWordLine(time, lrcWord));
    }

    for(auto e : lrcLines)
    {
        qDebug() << e.lrcTime << ":" << e.lrcText;
    }
    return true;
}

int LrcPage::getLrcWordLineIndexByTime(qint64 time)
{
    // 错误，当前没有播放音乐，或没歌词lrc文件
    if(lrcLines.isEmpty())
    {
        return -1;
    }

    // 刚开始
    if(time <= lrcLines[0].lrcTime)
    {
        return 0;
    }


    for(int i = 1; i < lrcLines.size(); i++)
    {
        if(time < lrcLines[i].lrcTime && time >= lrcLines[i - 1].lrcTime)
        {
            return i - 1;
        }
    }

    // 播放完所有歌词，收尾音乐部分
    return lrcLines.size()-1;
}

QString LrcPage::getLrcWordByIndex(int index)
{
    if(index < 0 || index >= lrcLines.size())
    {
        return "";
    }
    return lrcLines[index].lrcText;
}

void LrcPage::showLrcPageLineWord(qint64 time)
{
    int index = getLrcWordLineIndexByTime(time);

    if(index == -1)
    {
        ui->line1->setText("");
        ui->line2->setText("");
        ui->line3->setText("");
        ui->lineCenter->setText("暂无歌词");
        ui->line4->setText("");
        ui->line5->setText("");
        ui->line6->setText("");
    }
    else
    {
        ui->line1->setText(getLrcWordByIndex(index-3));
        ui->line2->setText(getLrcWordByIndex(index-2));
        ui->line3->setText(getLrcWordByIndex(index-1));
        ui->lineCenter->setText(getLrcWordByIndex(index));
        ui->line4->setText(getLrcWordByIndex(index+1));
        ui->line5->setText(getLrcWordByIndex(index+2));
        ui->line6->setText(getLrcWordByIndex(index+3));
    }
}

void LrcPage::setLrcMusicName(QString musicName)
{
    ui->musicName->setText(musicName);
}

void LrcPage::setLrcMusicSinger(QString musicSinger)
{
    ui->musicSinger->setText(musicSinger);
}

void LrcPage::on_hideBtn_clicked()
{
    lrcAnimation->start();
}
