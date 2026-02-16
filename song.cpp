#include "song.h"
#include "album.h"
#include "playablesong.h"

Song::Song() {

}

Song::Song(QString title, QString filePath){
    this->title = title;
    this->fileName = filePath;
}

// Album* Song::getAlbum(){
//     return this->album;
// }

void Song::addToAlbum(Album* album){
    this->album = album;
    this->cover = &album->cover;
    this->artists = album->artists; //Musi być jakiś check na czy są jakieś featy
}

QPixmap* Song::getCover(){
    return this->cover;
}

QString Song::getTitle(){
    return this->title;
}

PlayableSong* Song::makePlayable() const {
    PlayableSong* output = new PlayableSong(this);
    return output;
}

QString Song::getMainArtist(){
    return artists[0];
}

