#ifndef PLAYABLESONG_H
#define PLAYABLESONG_H

#include "song.h"
#include <QUrl>

class PlayableSong : public Song
{
private:
    float duration;
    float progress;
    QUrl file;

public:
    PlayableSong();
    PlayableSong(const Song*);
    ~PlayableSong();

    void close();
    QUrl* getFile();
};

#endif // PLAYABLESONG_H
