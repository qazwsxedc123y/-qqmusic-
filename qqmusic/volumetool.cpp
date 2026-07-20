#include "volumetool.h"
#include "ui_volumetool.h"

VolumeTool::VolumeTool(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::VolumeTool),
    isMuted(false),
    volumeRatio(20)
{
    ui->setupUi(this);

    setWindowFlags(Qt::Popup | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);

    // 透明背景设置
    // 在Windows上，如果使用了 Qt::FramelessWindowHint 但没有透明背景，没有控件的区域会显示为黑色
    setAttribute(Qt::WA_TranslucentBackground);

    // 自定义阴影效果
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(this);
    shadowEffect->setOffset(0, 0);        // 阴影偏移量（x=0, y=0）
    shadowEffect->setColor("#646464");    // 阴影颜色（灰色）
    shadowEffect->setBlurRadius(10);      // 模糊半径（10px）
    setGraphicsEffect(shadowEffect);

    // 设置静音按钮的图片
    ui->SilenceBtn->setIcon(QIcon(":/images/volumn.png"));
    // ⾳量的默认⼤⼩是20
    ui->outSlider->setGeometry(ui->outSlider->x(), 180 - 36 + 25, ui->outSlider->width(), 36);
    ui->sliderBtn->move(ui->sliderBtn->x(), ui->outSlider->y() - ui->sliderBtn->height()/2);
    ui->VolumeRatio->setText("20%");

    // 安装事件过滤器
    ui->SliderBox->installEventFilter(this);
}

VolumeTool::~VolumeTool()
{
    delete ui;
}

bool VolumeTool::eventFilter(QObject *object, QEvent *event)
{
    if(object == ui->SliderBox)
    {
        // 事件发生在SliderBox控件上
        if(event->type() == QEvent::MouseButtonPress)
        {
            // 鼠标按下事件
            calcVolume();
        }
        else if(event->type() == QEvent::MouseButtonRelease)
        {
            // 鼠标释放事件
            emit setMusicVolume(volumeRatio);
        }
        else if(event->type() == QEvent::MouseMove)
        {
            calcVolume();
            emit setMusicVolume(volumeRatio);
        }
        return true;
    }
    return QObject::eventFilter(object, event);
}

void VolumeTool::calcVolume()
{
    // 1. 将鼠标的位置转换为相对坐标，此处只要获取y坐标
    int height = ui->SliderBox->mapFromGlobal(QCursor().pos()).y();

    // 2. 合理性检测
    height = height < 25 ? 25 : height;       // 100%
    height = height > 205 ? 205 : height;     // 0%

    // 3. 调整sliderBtn位置
    ui->sliderBtn->move(ui->sliderBtn->x(), height - ui->sliderBtn->height()/2);

    // 4. 更新outline的位置和⼤⼩
    ui->outSlider->setGeometry(ui->outSlider->x(), height, ui->outSlider->width(), 205 - height);

    // 5. 计算⾳量⽐率
    volumeRatio = (int)((int)ui->outSlider->height()/(float)180*100);

    // 6. 设置labble
    ui->VolumeRatio->setText(QString::number(volumeRatio)+"%");
}

void VolumeTool::on_SilenceBtn_clicked()
{
    isMuted = !isMuted;
    if(isMuted)
    {
        // true 静音
        ui->SilenceBtn->setIcon(QIcon(":/images/silent.png"));
    }
    else
    {
        // 不是
        ui->SilenceBtn->setIcon(QIcon(":/images/volumn.png"));
    }
    emit setIsMute(isMuted);
}
