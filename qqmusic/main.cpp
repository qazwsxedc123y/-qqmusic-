#include "qqmusic.h"

#include <QApplication>
#include <QSharedMemory>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // 创建共享内存
    QSharedMemory sharedMem("QQMusic");

    // 第一次运行：共享内存尚未创建，attach() 返回 false，继续正常启动
    // 第二次运行：共享内存已存在，attach() 返回 true，检测到重复实例后退出
    // 确保同一时刻只有一个程序实例在运行
    if(sharedMem.attach())
    {
        QMessageBox::information(nullptr, "QQMusic提示", "已有QQMusic运行...");
        return 0;
    }
    sharedMem.create(1);
    QQMusic w;
    w.show();
    return a.exec();
}
