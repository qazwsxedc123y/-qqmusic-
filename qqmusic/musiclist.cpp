#include "musiclist.h"

MusicList::MusicList()
{

}

void MusicList::addMusicByUrl(const QList<QUrl> &urls)
{
    for(auto musicurl : urls)
    {
        // 检测音乐文件，挑出来

        // 如果该文件已经在musicList中，就不在添加
        // 过滤方式：将当前将要添加到musicList中的文件的路径，与musicList中已经存在的
        //          歌曲文件路劲对比，如果相同则歌曲已经存在，如果不同说明还没有添加过，则添加

        QString musicPath = musicurl.toLocalFile();
        if(musicPaths.contains(musicPath))
            continue;

        // 歌曲不存在
        musicPaths.insert(musicPath);

        QMimeDatabase t;
        QMimeType type = t.mimeTypeForFile(musicurl.toLocalFile());
        QString typeName = type.name();
        if(typeName == "audio/mpeg" || typeName == "audio/flac" || typeName == "audio/wav")
        {
            // 添加到musicList中
            Music music(musicurl);
            musicList.push_back(music);
        }
    }
}

QVector<Music>::iterator MusicList::begin()
{
    return musicList.begin();
}

QVector<Music>::iterator MusicList::end()
{
    return musicList.end();
}

QVector<Music>::iterator MusicList::findMusicById(const QString &musicid)
{
    for(auto e = begin(); e != end(); ++e)
    {
        if(e->getMusicId() == musicid)
        {
            return e;
        }
    }
    return end();
}

void MusicList::writeMusicToDB()
{
    for(auto music : musicList)
    {
        // 直接插入到数据库即可
        music.insertMusicToDB();
    }
}

void MusicList::readFromDB()
{
    QSqlQuery query;
    query.prepare("SELECT musicId, musicName, musicSinger, albumName, musicUrl,duration, isLike, isRecent FROM MusicInfo");
    if(!query.exec())
    {
        qDebug()<<"数据库查询失败:"<<query.lastError().text();
        return;
    }
    while(query.next())
    {
        Music music;
        music.setMusicId(query.value(0).toString());
        music.setMusicName(query.value(1).toString());
        music.setMusicSinger(query.value(2).toString());
        music.setMusicAlbum(query.value(3).toString());
        music.setMusicUrl(QUrl::fromLocalFile(query.value(4).toString()));
        music.setMusicDuration(query.value(5).toLongLong());
        music.setIsLike(query.value(6).toBool());
        music.setIsRecent(query.value(7).toBool());

        musicList.push_back(music);
//        qDebug() << music.getMusicName();
//        qDebug() << musicList.size();

        // 防止相同目录下的歌曲被重复加载
        musicPaths.insert(music.getMusicUrl().toLocalFile());
    }
}
