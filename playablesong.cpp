#include "playablesong.h"
#include <QMessageBox>

PlayableSong::PlayableSong() {}

PlayableSong::PlayableSong(const Song *song) : Song(*song){
    this->file = QUrl::fromLocalFile(fileName);
}

PlayableSong::~PlayableSong(){
    this->file.clear();
}

void PlayableSong::close(){
    delete this;
}

QUrl* PlayableSong::getFile(){
    return &this->file;
}
