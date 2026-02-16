#include "album.h"
#include "song.h"

Album::Album() {

}

Album::Album(QString title, QString artist, QPixmap cover){
    this->title = title;
    this->cover = cover;
    this->artists.append(artist);
    this->cover.setDevicePixelRatio(7.0);
}

void Album::addSong(Song &song){
    this->songs.append(&song);
    song.addToAlbum(this);
}

