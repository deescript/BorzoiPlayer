#include "audioplayer.h"
#include <QMediaDevices>
#include <QAudioDevice>
#include <iostream>
#include <QTimer>

AudioPlayer::AudioPlayer() {
    output->setDevice(QMediaDevices::defaultAudioOutput());
    player->setAudioOutput(output);
    output->setVolume(1.0f);
    connect(player, SIGNAL(errorOccurred(QMediaPlayer::Error,QString)), this, SLOT(mediaError(QMediaPlayer::Error,QString)));
    connect(player, SIGNAL(mediaStatusChanged(QMediaPlayer::MediaStatus)), this, SLOT(changedStatus(QMediaPlayer::MediaStatus)));
    connect(player, SIGNAL(positionChanged(qint64)), this, SLOT(positionChanged(qint64)));
}

void AudioPlayer::addToQueue(PlayableSong *s) {
    queue.append(s);
    emit queueChanged(queue);
}

void AudioPlayer::addToQueue(Song* s) {
    queue.append(s);
    emit queueChanged(queue);
}

void AudioPlayer::play() {
    if (currentSong == nullptr){
        if(!queue.isEmpty()){
            currentSong = queue[0]->makePlayable();
            emit songChanged(currentSong);
        }
        else {
            return;
        }
    }
    if(player->source() == QUrl()){
        player->setSource(*currentSong->getFile());
    }
    if(player->position()==0){
        QTimer::singleShot(50, [this]() {
            player->setPosition(1);
        });
    }
    player->play();
    playing = true;
    emit playingChanged(isPlaying());
    //std::cout << "PlaybackState: " << player->playbackState() << std::endl;
    //std::cout << "Song: " << currentSong->getTitle().toStdString() << std::endl;
}

void AudioPlayer::next() {
    if(playing){
        this->stop();
        player->stop();
        playing = false;
    }
    if(currentSong != nullptr)
        currentSong->close();
    if(!queue.isEmpty()){
        queue.removeFirst();
        if(!queue.isEmpty()){
            currentSong = queue[0]->makePlayable();
        }
        else{
            emit queueChanged(queue);
            currentSong = nullptr;
            emit noSong();
            return;
        }
    }
    else {
        emit queueChanged(queue);
        return;
    }
    player->setSource(QUrl());
    player->setPosition(0);
    emit songChanged(queue[0]);
    emit queueChanged(queue);
    this->play();
}

void AudioPlayer::stop(){
    player->pause();
    playing = false;
    emit playingChanged(isPlaying());
}

bool AudioPlayer::isPlaying() {
    return playing;
}

void AudioPlayer::mediaError(QMediaPlayer::Error error, const QString errorString)
{
    std::cout << "Media Error: " << error << std::endl;
}
void AudioPlayer::changedStatus(QMediaPlayer::MediaStatus status)
{
    std::cout << "Status changed to: " << status << std::endl;
}

void AudioPlayer::positionChanged(qint64 pos){
    if(pos == player->duration()){
        this->next();
    }
    int duration = player->duration()/500;
    if (pos > 0) {
        int progress_local = pos/500;
        if(progress_local != this->progress){
            this->progress = progress_local;
            emit progressChanged(progress, duration);
        }
    }

}

void AudioPlayer::setPosition(qint64 pos){
    player->setPosition(pos);
}


void AudioPlayer::noSong();
