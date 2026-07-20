#include "qqmusic.h"
#include "ui_qqmusic.h"

void QQMusic::mousePressEvent(QMouseEvent *event)
{
    // event->globalPos()：⿏标按下事件发⽣时，光标相对于屏幕左上⻆位置
    // frameGeometry().topLeft(): ⿏标按下事件发⽣时，窗⼝左上⻆位置
    // geometry(): 不包括边框及顶部标题区的范围
    // frameGeometry(): 包括边框及顶部标题区的范围
    if(event->button() == Qt::LeftButton)
    {
        isDrag = true;
        dragPosition = event->globalPos() - frameGeometry().topLeft();
        return ;
    }
    // 剩余情况
    QWidget::mousePressEvent(event);
}

void QQMusic::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons() == Qt::LeftButton && isDrag)
    {
        // 移动左上角坐标即可
        move(event->globalPos() - dragPosition);
        return ;
    }
    // 剩余情况
    QWidget::mouseMoveEvent(event);
}

QQMusic::QQMusic(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::QQMusic)
    , currentIndex(-1)
    , isDrag(false)
    , curHallPage(0)
{
    ui->setupUi(this);

    // 窗口控件
    initUI();

    // 数据库初始化
    initSQLite();

    // 播放器
    initPlayer();

    // 数据库同步
    initMusicList();

    // 关联所有信号与槽
    connectSignalAndSlot();
}

QQMusic::~QQMusic()
{
    delete ui;
}

void QQMusic::initUI()
{
    // 设置无边框窗口，窗口将来为无标题栏
    this->setWindowFlag(Qt::WindowType::FramelessWindowHint);
    // 窗口背景设置透明
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowIcon(QIcon(":/images/tubiao.png"));

    this->backgroundIsNight = false; // 默认情况，背景为白天
    ui->Skin->setIcon(QIcon(":/images/day.png"));

    // 禁止按钮
    ui->Max->setEnabled(false);

    // 添加系统托盘
    QSystemTrayIcon* trayIcon = new QSystemTrayIcon(this);
    trayIcon->setIcon(QIcon(":/images/tubiao.png"));
    trayIcon->show();
    // 托盘添加菜单
    QMenu* trayMenu = new QMenu();
    trayMenu->addAction("显示", this, &QWidget::showNormal);
    trayMenu->addAction("退出", this, &QQMusic::QQMusicQuit);
    trayIcon->setContextMenu(trayMenu);

    // 窗口设置阴影效果
    QGraphicsDropShadowEffect* shadoweffect = new QGraphicsDropShadowEffect(this);
    shadoweffect->setOffset(0,0); // 设置阴影偏移
    shadoweffect->setColor("#000000"); // 设置阴影颜⾊：⿊⾊
    shadoweffect->setBlurRadius(10); // 设置阴影的模糊半径
    this->setGraphicsEffect(shadoweffect);

    //设置BodyLeft中6个BtForm信息
    ui->Rec->seticon(":/images/rec.png", "推荐", 0);
    ui->Radio->seticon(":/images/radio.png", "电台", 1);
    ui->MusicHall->seticon(":/images/music.png", "官方歌单", 2);
    ui->Like->seticon(":/images/like.png", "我喜欢", 3);
    ui->Local->seticon(":/images/local.png", "本地下载", 4);
    ui->Recent->seticon(":/images/recent.png", "最近播放", 5);

    // 推荐设置为初始页，动画默认显示
    ui->Rec->showAnimal();
    ui->stackedWidget->setCurrentIndex(0);
    ui->Rec->setStyleSheet("#BtStyle{ background:rgb(0, 255, 127);} *{color:#F6F6F6;}");

    // 初始化推荐界面
    srand(time(NULL));
    ui->RecMusicBox->initRecBoxUi(randomPiction("推荐"), 1);
    ui->SupplyMusicBox->initRecBoxUi(randomPiction("推荐"), 2);

    ui->SelectedRadiaBox->initRecBoxUi(randomPiction("乐馆"), 1);
    ui->HotRadiaBox->initRecBoxUi(randomPiction("乐馆"), 1);

    ui->PlaylistBox->initRecBoxUi(randomPiction("歌单"), 2);
    ui->PlaylistBox->setBtnNoVisible();

    // 设置三个页面基本信息 commonpage

    ui->LikePage->setCommonPageUI("我喜欢", ":/images/ilikebg.png");
    ui->LocalPage->setCommonPageUI("本地音乐", ":/images/localbg.png");
    ui->RecentPage->setCommonPageUI("最近播放", ":/images/recentbg.png");

    // 设置默认播放状态的图片：暂停
    ui->Play->setIcon(QIcon(":/images/play_2.png"));
    // 设置默认播放模式的图片:随机
    ui->PlayMode->setIcon(QIcon(":/images/shuffle_2.png"));
    ui->PlayMode->setToolTip("随机播放");

    // 创建⾳量调节窗⼝对象并挂到对象树
    volumeTool = new VolumeTool(this);

    // 设置localPage为当前页面

    // 后续修改，推荐页为首页
    // ui->stackedWidget->setCurrentIndex(4);
    currentPage = ui->LocalPage;

    // 实例化lrcPaege
    lrcPage = new LrcPage(this);
    lrcPage->hide();

    // 初始化上移动画对象
    lrcAnimation = new QPropertyAnimation(lrcPage, "geometry", this);
    lrcAnimation->setDuration(500);
    lrcAnimation->setStartValue(QRect(10, 10+lrcPage->height(), lrcPage->width(), lrcPage->height()));
    lrcAnimation->setEndValue(QRect(10, 10, lrcPage->width(), lrcPage->height()));
}

void QQMusic::initSQLite()
{
    // 1. 进行数据库驱动加载
    QSqlDatabase sqlite = QSqlDatabase::addDatabase("QSQLITE");

    // 2. 设置数据库名称
    sqlite.setDatabaseName("QQMusic.db");

    // 3. 打开
    if(!sqlite.open())
    {
        QMessageBox::critical(this, "QQMusic", "数据库打开失败!");
        return;
    }

    qDebug()<<"QQMusic数据库连接成功";

    // 4. 创建表
    QString sql = "CREATE TABLE IF NOT EXISTS MusicInfo(\
                      id INTEGER PRIMARY KEY AUTOINCREMENT,\
                      musicId varchar(50) UNIQUE,\
                      musicName varchar(50),\
                      musicSinger varchar(50), \
                      albumName varchar(50),\
                      musicUrl varchar(256),\
                      duration BIGINT,\
                      isLike INTEGER,\
                      isRecent INTEGER)";

    QSqlQuery query;
    if(!query.exec(sql))
    {
        QMessageBox::critical(this, "QQMusic", "初始化错误!");
        return;
    }

    qDebug()<<"QQMusic表创建成功!!!";
}

void QQMusic::initMusicList()
{
    musicList.readFromDB();

    ui->LikePage->setMusciListType(PageType::LIKE_PAGE);
    ui->LikePage->reFresh(musicList);

    ui->LocalPage->setMusciListType(PageType::LOCAL_PAGE);
    ui->LocalPage->reFresh(musicList);
    // 将localPage中的歌曲添加到媒体播放列表中
    ui->LocalPage->addMusicToPlaylist(musicList, playList);

    ui->RecentPage->setMusciListType(PageType::RECENT_PAGE);
    ui->RecentPage->reFresh(musicList);
}

void QQMusic::onBtFormClick(int id)
{
    // 切换为索引为id
    // 获取当前所有的BtForm
    // 进行删选出id
    QList<BtForm*> buttonList = this->findChildren<BtForm*>();
    for(BtForm* btitem : buttonList)
    {
        if(id != btitem->getId())
        {
            // qDebug() << btitem->getId();
            btitem->clearBackground(backgroundIsNight); // 发现实际情况下默认的rec无法清楚
        }
    }
    // 修改页面为id
    ui->stackedWidget->setCurrentIndex(id);
    AnimationIdShow(id);
    // qDebug() << "切换页面" << id;
    isDrag = false;
}

void QQMusic::connectSignalAndSlot()
{
    // 设置关联BtForm的点击
    connect(ui->Rec, &BtForm::btclick, this, &QQMusic::onBtFormClick);
    connect(ui->Radio, &BtForm::btclick, this, &QQMusic::onBtFormClick);
    connect(ui->MusicHall, &BtForm::btclick, this, &QQMusic::onBtFormClick);
    connect(ui->Like, &BtForm::btclick, this, &QQMusic::onBtFormClick);
    connect(ui->Local, &BtForm::btclick, this, &QQMusic::onBtFormClick);
    connect(ui->Recent, &BtForm::btclick, this, &QQMusic::onBtFormClick);

    // 关联commonpage发送来的updateLikeMusic信号
    connect(ui->LikePage, &commonpage::updateLikeMusic, this, &QQMusic::UpdateMusicListLike);
    connect(ui->LocalPage, &commonpage::updateLikeMusic, this, &QQMusic::UpdateMusicListLike);
    connect(ui->RecentPage, &commonpage::updateLikeMusic, this, &QQMusic::UpdateMusicListLike);

    // 关联commonpage中所有点击播放全部,其commonpage发送的信号，接收到即可
    connect(ui->LikePage, &commonpage::playAll, this, &QQMusic::onPlayAll);
    connect(ui->LocalPage, &commonpage::playAll, this, &QQMusic::onPlayAll);
    connect(ui->RecentPage, &commonpage::playAll, this, &QQMusic::onPlayAll);

    // 关联commonpage中QListWidget中双击的元素,其commonpage发送的信号，接收到即可
    connect(ui->LikePage, &commonpage::playMusicByIndex, this, &QQMusic::playMusicByIndex);
    connect(ui->LocalPage, &commonpage::playMusicByIndex, this, &QQMusic::playMusicByIndex);
    connect(ui->RecentPage, &commonpage::playMusicByIndex, this, &QQMusic::playMusicByIndex);

    // 处理静音
    connect(volumeTool, &VolumeTool::setIsMute, this, &QQMusic::setMusicIsMute);

    // 处理音量大小
    connect(volumeTool, &VolumeTool::setMusicVolume, this, &QQMusic::setMusicVolume);

    // 歌曲播放滑动条滑动
    connect(ui->ProcessBar, &MusicSlider::setMusicSliderPositon, this, &QQMusic::MusicSliderChanged);
}

void QQMusic::AnimationIdShow(int id)
{
    switch(id)
    {
        case 0: ui->Rec->showAnimal(); break;
        case 1: ui->Radio->showAnimal(); break;
        case 2: ui->MusicHall->showAnimal(); break;
        case 3: ui->Like->showAnimal(); break;
        case 4: ui->Local->showAnimal(); break;
        default: ui->Recent->showAnimal(); break;
    }
}

QJsonArray QQMusic::randomPiction(QString text)
{
    // 需要设置推荐⽂本 + 推荐图⽚路径
    //       setText     setImage
    QVector<QString> vecImageName;
    vecImageName<<"001.png"<<"003.png"<<"004.png"<<"005.png"<<"006.png"<<"007.png"
                <<"008.png"<<"009.png"<<"010.png"<<"011.png"<<"012.png"<<"013.png"
                <<"014.png"<<"015.png"<<"016.png"<<"017.png"<<"018.png"<<"019.png"
                <<"020.png"<<"021.png"<<"022.png"<<"023.png"<<"024.png"<<"025.png"
                <<"026.png"<<"027.png"<<"028.png"<<"029.png"<<"030.png"<<"031.png"
                <<"032.png"<<"033.png"<<"034.png"<<"035.png"<<"036.png"<<"037.png"
                <<"038.png"<<"039.png"<<"040.png";
    // 乱序获取
    std::random_shuffle(vecImageName.begin(), vecImageName.end());

    // 设定名称
    QJsonArray objArray;
    for(int i = 0; i < vecImageName.size(); ++i)
    {
        QJsonObject obj;
        obj.insert("path", ":/images/rec/"+vecImageName[i]);

        QString strText = QString(text + "-%1").arg(i, 3, 10, QChar('0'));
        obj.insert("text", strText);

        objArray.append(obj);
    }

    return objArray;
}

void QQMusic::UpdateMusicListLike(bool isLike, QString musicId)
{
    // 找到，修改islike属性
    auto it = musicList.findMusicById(musicId);
    if(it != musicList.end()) it->setIsLike(isLike);

    // 通知三个页面修改
    ui->LikePage->reFresh(musicList);
    ui->LocalPage->reFresh(musicList);
    ui->RecentPage->reFresh(musicList);
}

void QQMusic::initPlayer()
{
    player = new QMediaPlayer(this);
    playList = new QMediaPlaylist(this);

    // 设置默认播放模式：循环播放
    playList->setPlaybackMode(QMediaPlaylist::Random);

    // 设置给播放器
    player->setPlaylist(playList);

    // 默认音量 20%
    player->setVolume(20);

    // 设置默认为停止
    player->stop();

    // 播放状态改变时：暂停和播放之间切换
    connect(player, &QMediaPlayer::stateChanged, this, &QQMusic::PlayStateChanged);

    // 歌曲切换，总时长发生变化
    connect(player, &QMediaPlayer::durationChanged, this, &QQMusic::durationChanged);

    // 当前播放时长发生变化
    connect(player, &QMediaPlayer::positionChanged, this, &QQMusic::curentDurationChanged);

    // 关联QMediaPlayer::metaDataAvailableChanged,歌曲切换，更新歌曲信息
    connect(player, &QMediaPlayer::metaDataAvailableChanged, this, &QQMusic::updateMetaData);

    // 当playlist中播放源发生变化时，修改最近播放列表
    connect(playList, &QMediaPlaylist::currentIndexChanged, this, &QQMusic::currentIndexChanged);
}

void QQMusic::onPlayAll(PageType pageType)
{
    commonpage* pagetype = nullptr;
    switch (pageType)
    {
    case(LOCAL_PAGE):
        pagetype = ui->LocalPage;
        break;
    case(LIKE_PAGE):
        pagetype = ui->LikePage;
        break;
    case(RECENT_PAGE):
        pagetype = ui->RecentPage;
        break;
    default:
        qDebug()<<"还在开发中";
    }

    // page中记录的就是要播放的页面
    playAllOfCommonPage(pagetype, 0);
}

void QQMusic::playAllOfCommonPage(commonpage *page, int index)
{
    currentPage = page;
    // 先清空
    playList->clear();

    // 后设置
    // 先添加
    page->addMusicToPlaylist(musicList, playList);

    // 第0首开始
    playList->setCurrentIndex(index);

    player->play();
}

void QQMusic::playMusicByIndex(commonpage *page, int index)
{
    playAllOfCommonPage(page, index);
}

void QQMusic::PlayStateChanged()
{
    if(player->state() == QMediaPlayer::PlayingState)
    {
        // 正在播放
        ui->Play->setIcon(QIcon(":/images/play_on.png"));
    }
    else
    {
        // 暂停播放
        ui->Play->setIcon(QIcon(":/images/play3.png"));
    }
}

void QQMusic::currentIndexChanged(int index)
{
    currentIndex = index;
    // 先找到当前播放歌曲id，修改isrecent属性
    qDebug() << "最近音乐添加";
    const QString& musicId = currentPage->getMusicIdByIndex(index);

    auto it = musicList.findMusicById(musicId);
    if(it != musicList.end())
    {
        it->setIsRecent(true);
    }
    ui->RecentPage->reFresh(musicList);
}

void QQMusic::setMusicIsMute(bool isMute)
{
    player->setMuted(isMute);
}

void QQMusic::setMusicVolume(int volume)
{
    player->setVolume(volume);
}

void QQMusic::durationChanged(qint64 duration)
{
    totalDuration = duration;
    ui->TotalTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0')).arg(duration/1000%60, 2, 10,QChar('0')));
}

void QQMusic::curentDurationChanged(qint64 duration)
{
    ui->CurrentTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0')).arg(duration/1000%60, 2, 10,QChar('0')));

    // 同时更新进度条
    ui->ProcessBar->setSlider((float)duration/(float)totalDuration);

    // 同步歌词
    if(currentIndex >= 0)
    {
        lrcPage->showLrcPageLineWord(duration);
    }
}

void QQMusic::MusicSliderChanged(float value)
{
    qDebug() << "滑动";
    // 计算当前播放时长
    qint64 curDuration = (qint64)(totalDuration * value);
    ui->CurrentTime->setText(QString("%1:%2").arg(curDuration/1000/60, 2, 10, QChar('0')).arg(curDuration/1000%60, 2, 10,QChar('0')));

    // 修改界面现实当前时间
    // curentDurationChanged(curDuration);
    player->setPosition(curDuration);
}

void QQMusic::updateMetaData(bool available)
{
    (int) available;
    // 歌曲名称、歌曲作者直接到Musci对象中获取
    // 根据下标获取当前播放歌曲元数据
    QString id = currentPage->getMusicIdByIndex(currentIndex);
    auto it = musicList.findMusicById(id);

    QString musicName("未知歌曲");
    QString musicSinger("未知歌手");
    if(it != musicList.end())
    {
        musicName = it->getMusicName();
        musicSinger = it->getMusicSinger();

        // 获取lrc文件的路径
        QString lrcPath = it->getLrcFilePath();

        // 解析lrc文件
        lrcPage->parseLrc(lrcPath);

        // 设置歌手与歌名
        lrcPage->setLrcMusicName(musicName);
        lrcPage->setLrcMusicSinger(musicSinger);
    }

    ui->MusicName->setText(musicName);
    ui->MusicSinger->setText(musicSinger);

    // 获取封面图，通过元数据来获取
    QVariant coverimage = player->metaData("ThumbnailImage");
    if(coverimage.isValid())
    {
        QImage image = coverimage.value<QImage>();
        ui->MusicCover->setPixmap(QPixmap::fromImage(image));
        currentPage->setMusicImage(QPixmap::fromImage(image));
    }
    else
    {
        qDebug()<<"歌曲没有封面图";
        // 可以设置默认图片
        QString path = ":/images/rec/001.png";
        ui->MusicCover->setPixmap(path);
        currentPage->setMusicImage(path);
    }
    ui->MusicCover->setFixedSize(60, 60);
    ui->MusicCover->setScaledContents(true);
}

void QQMusic::QQMusicQuit()
{
    // 写入数据库
    musicList.writeMusicToDB();

    // 断开数据库连接
    sqlite.close();

    // 关闭窗口
    close();
}

void QQMusic::on_Volume_clicked()
{
    // 先要调整窗⼝的显⽰位置，否则该窗⼝在主窗⼝的左上⻆
    // 1.获取该按钮左上⻆的图标
    QPoint point = ui->Volume->mapToGlobal(QPoint(0, 0));

    // 2. 计算volume窗⼝的左上⻆位置
    QPoint volumeLeftTop = point - QPoint(volumeTool->width()/2, volumeTool->height());

    // 微调窗⼝位置
    volumeLeftTop.setY(volumeLeftTop.y()-10);
    volumeLeftTop.setX(volumeLeftTop.x()+18);

    // 3. 移动窗⼝位置
    volumeTool->move(volumeLeftTop);

    // 4. 将窗⼝显⽰出来
    volumeTool->show();
}

void QQMusic::on_AddLocal_clicked()
{
    // 添加歌曲
    // 1. 创建⼀个⽂件对话框
    QFileDialog fileDialog(this);
    fileDialog.setWindowTitle("添加本地⾳乐");

    // 2. 创建⼀个打开格式的⽂件对话框
    fileDialog.setAcceptMode(QFileDialog::AcceptOpen);

    // 3.设置对话框模式
    // 只能选择⽂件，并且⼀次性可以选择多个存在的⽂件
    fileDialog.setFileMode(QFileDialog::ExistingFiles);

    // 4. 设置对话框的MIME过滤器
    QStringList mimeList;
    mimeList<<"application/octet-stream";
    fileDialog.setMimeTypeFilters(mimeList);
    // 5. 设置对话框默认的打开路径,设置⽬录为当前⼯程所在⽬录
    QDir dir(QDir::currentPath());
    // qDebug() << dir;
    dir.cdUp();

    QString musicPath = dir.path()+"/qqmusic/musics";

    fileDialog.setDirectory(musicPath);
    // 6. 显⽰对话框，并接收返回值
    // 模态对话框, exec内部是死循环处理
    if(fileDialog.exec() == QFileDialog::Accepted)
    {
        // 切换到本地⾳乐界⾯，因为加载完的⾳乐需要在本地⾳乐界⾯显⽰

        // bug
        onBtFormClick(4);
        ui->Local->updateBackground();
//        ui->stackedWidget->setCurrentIndex(4);
//        AnimationIdShow(4);

        // 获取对话框的返回值
        QList<QUrl> urls = fileDialog.selectedUrls();
        // 拿到后，进行管理
        musicList.addMusicByUrl(urls);
        ui->LocalPage->reFresh(musicList);

        // 将LocalPage中的歌曲添加到媒体播放列表中
        ui->LocalPage->addMusicToPlaylist(musicList, playList);
    }
}

void QQMusic::on_Play_clicked()
{
    // qDebug() << player->state() << "播放状态改变";
    if(player->state() == QMediaPlayer::PlayingState)
    {
        // 正在播放，点击后设置为暂停
        // qDebug() << "1";
        player->pause();
        ui->Play->setIcon(QIcon(":/images/play3.png"));
    }
    else if(player->state() == QMediaPlayer::PausedState)
    {
        // 暂停播放，点击后设置为播放
        // qDebug() << "2";
        player->play();
        ui->Play->setIcon(QIcon(":/images/play_on.png"));
    }
    else if(player->state() == QMediaPlayer::StoppedState)
    {
        // 暂停停止（默认），点击后设置为播放
        // qDebug() << "3";
        player->play();
        ui->Play->setIcon(QIcon(":/images/play_on.png"));
    }
}

void QQMusic::on_PlayUp_clicked()
{
    // 上一首
    playList->previous();
}

void QQMusic::on_PlayDown_clicked()
{
    // 下一首
    playList->next();
}

void QQMusic::on_PlayMode_clicked()
{
    // 播放模式：循环播放、随机播放、单曲循环三种模式
    if(playList->playbackMode() == QMediaPlaylist::Loop)
    {
        // 循环播放 -> 随机播放
        ui->PlayMode->setToolTip("随机播放");
        playList->setPlaybackMode(QMediaPlaylist::Random);

        // bug
        // ui->PlayMode->setIcon(QIcon(":/images/shuffle_2.png"));

    }
    else if(playList->playbackMode() == QMediaPlaylist::Random)
    {
        // 随机播放 -> 单曲播放
        ui->PlayMode->setToolTip("单曲循环");
        playList->setPlaybackMode(QMediaPlaylist::CurrentItemInLoop);

        // bug 不能这样，会导致只能在这修改
        // 设置为关联信号
        // ui->PlayMode->setIcon(QIcon(":/images/single_play.png"));
    }
    else if(playList->playbackMode() == QMediaPlaylist::CurrentItemInLoop)
    {
        // 单曲播放 -> 循环播放
        ui->PlayMode->setToolTip("循环播放");
        playList->setPlaybackMode(QMediaPlaylist::Loop);

        // bug
        // ui->PlayMode->setIcon(QIcon(":/images/list_play.png"));
    }
    else
    {
        qDebug()<<"播放模式错误";
    }
}

void QQMusic::on_Words_clicked()
{
    lrcPage->show();
    lrcAnimation->start();
}

void QQMusic::on_Quit_clicked()
{
    hide();
}

void QQMusic::on_Skin_clicked()
{
    // 切换 白天 黑夜
    this->backgroundIsNight = !this->backgroundIsNight;
    if(!this->backgroundIsNight)
    {
        // 白天
        ui->Background->setStyleSheet("");
        ui->Skin->setIcon(QIcon(":/images/day.png"));
    }
    else
    {
        // 黑夜
        ui->Background->setStyleSheet("background-color: #4d4d4d; color: #ffffff;");
        // ui->ProcessBar->setStyleSheet("background-color: #3d3d3d; color: #ffffff;");
        ui->Skin->setIcon(QIcon(":/images/night.png"));
    }
}

void QQMusic::on_Min_clicked()
{
    showMinimized();
}

void QQMusic::on_pushButton1_clicked()
{
    if(curHallPage != 0)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 0;
    }
}

void QQMusic::on_pushButton2_clicked()
{
    if(curHallPage != 1)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 1;
    }
}

void QQMusic::on_pushButton3_clicked()
{
    if(curHallPage != 2)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 2;
    }
}

void QQMusic::on_pushButton4_clicked()
{
    if(curHallPage != 3)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 3;
    }
}

void QQMusic::on_pushButton5_clicked()
{
    if(curHallPage != 4)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 4;
    }
}

void QQMusic::on_pushButton_6_clicked()
{
    if(curHallPage != 5)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 5;
    }
}

void QQMusic::on_pushButton_7_clicked()
{
    if(curHallPage != 6)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 6;
    }
}

void QQMusic::on_pushButton_8_clicked()
{
    if(curHallPage != 7)
    {
        ui->PlaylistBox->changePage();
        curHallPage = 7;
    }
}
