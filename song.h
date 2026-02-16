#include <QString>
#include <QFile>
#include <QPixmap>

#ifndef SONG_H
#define SONG_H

class Album;
class PlayableSong;
class Song
{
protected:
    Album* album;
    QString title;
    QString fileName;
    QList<QString> artists;
    QPixmap* cover;
public:
    Song();
    Song(QString title, QString filePath);//Tymczasowy
    void addToAlbum(Album* album);
    QPixmap* getCover();
    QString getTitle();
    PlayableSong* makePlayable() const;
    QString getMainArtist();
    //Album* getAlbum();
};

#endif // SONG_H
