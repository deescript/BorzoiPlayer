#include <QList>
#include <QPixmap>
#include <QFile>

#ifndef ALBUM_H
#define ALBUM_H

class Song;
class Album
{
    friend Song;
private:
    QList<Song*> songs;
    QString title;
    QList<QString> artists; //Później jako osobna klasa
    QPixmap cover;

public:
    Album();
    Album(QString title, QString artist, QPixmap cover); //Tymczasowy konstruktor testowy
    void addSong(Song &song);
};

#endif // ALBUM_H
