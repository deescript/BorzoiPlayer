#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H

#include <QMediaPlayer>
#include "playablesong.h"
#include <QAudioOutput>

class AudioPlayer : public QObject
{
    Q_OBJECT
private:
    QMediaPlayer *player = new QMediaPlayer(this);
    QAudioOutput *output = new QAudioOutput(this);
    PlayableSong* currentSong = nullptr;
    QList<Song*> queue;
    bool playing = false;
    float progress = 0.0f;
signals:
    void progressChanged(int, int);
    void playingChanged(bool);
    void songChanged(Song*);
    void queueChanged(QList<Song*>);
    void noSong();
private slots:
    void changedStatus(QMediaPlayer::MediaStatus);
    void mediaError(QMediaPlayer::Error, QString);
    void positionChanged(qint64);
    void setPosition(qint64);
public:
    AudioPlayer();
    void addToQueue(PlayableSong*);
    void addToQueue(Song *s);
    void play();
    void stop();
    void next();
    bool isPlaying();
};

#endif // AUDIOPLAYER_H
