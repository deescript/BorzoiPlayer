#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "song.h"
#include "album.h"
#include "audioplayer.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void testSetup();
signals:
    void sliderMoved(qint64);
private slots:
    void on_pause_clicked();
    void progressBarUpdate(int, int);
    void on_next_clicked();
    void playerPlayingChanged(bool);
    void changeSong(Song*);
    void newSongPopup();
    void reloadQueue(QList<Song*>);

    void on_slider_sliderMoved(int position);

private:
    Ui::MainWindow *ui;
    AudioPlayer player = AudioPlayer();
    QPixmap* displayedCover;
    void makeConnections();
};
#endif // MAINWINDOW_H
