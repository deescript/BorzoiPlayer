#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "addsong.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    makeConnections();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::testSetup(){
    bool imgError = 0;
    QImage cover;
    cover.load("C:/Users/Adam/Documents/MusicPlayer/res/ostatni kontynent/cover.jpg");
    Album* testAlbum = new Album("demo", "Ostatni Kontynent", QPixmap::fromImage(cover));
    Song* testSong1 = new Song("38", "C:/Users/Adam/Documents/MusicPlayer/res/ostatni kontynent/ostatni kontynent - demo - 01 38.mp3");
    Song* testSong2 = new Song("stringray blast!!", "C:/Users/Adam/Documents/MusicPlayer/res/ostatni kontynent/ostatni kontynent - demo - 02 stingray blast!!.mp3");
    testAlbum->addSong(*testSong1);
    player.addToQueue(testSong1);
    testAlbum->addSong(*testSong2);
    player.addToQueue(testSong2);
    resize(minimumSizeHint());
}

void MainWindow::on_pause_clicked()
{
    if(player.isPlaying())
        player.stop();
    else
        player.play();
}
//szczerze zmiana duration powinna byc przy zmianie piosekni ale whatever
void MainWindow::progressBarUpdate(int progress, int max){
    QSlider* progressBar = this->ui->slider;
    progressBar->setMaximum(max);
    progressBar->setValue(progress);
    QString songTimer;
    songTimer.append(QString::number(progress/120) + ":");
    songTimer.append((progress/2%60 < 10) ? "0" + QString::number((progress/2)%60) :QString::number((progress/2)%60));
    songTimer.append("/" + QString::number(max/120) + ":");
    songTimer.append(((max/2)%60 < 10) ? "0" + QString::number((max/2)%60) : QString::number((max/2)%60));
    this->ui->timer->setText(songTimer);
}

void MainWindow::on_next_clicked()
{
    player.next();
}

void MainWindow::playerPlayingChanged(bool playing){
    this->ui->pause->setText((playing) ? "| |" : ">");
}

void MainWindow::changeSong(Song* song){
    this->ui->name->setText(song->getMainArtist() + " - " + song->getTitle());
    if(song->getCover() != displayedCover){
        Song s = *song;
        this->ui->album->setPixmap(*s.getCover());
        displayedCover = song->getCover();
    }
}

void MainWindow::makeConnections(){
    connect(&player, SIGNAL(progressChanged(int,int)), this, SLOT(progressBarUpdate(int,int)));
    connect(&player, SIGNAL(playingChanged(bool)), this, SLOT(playerPlayingChanged(bool)));
    connect(&player, SIGNAL(songChanged(Song*)), this, SLOT(changeSong(Song*)));
    connect(&player, SIGNAL(queueChanged(QList<Song*>)), this, SLOT(reloadQueue(QList<Song*>)));
    connect(this, SIGNAL(sliderMoved(qint64)), &player, SLOT(setPosition(qint64)));
    connect(this->ui->actionPiosenka, SIGNAL(triggered), this, SLOT(newSongPopup));
}

void MainWindow::on_slider_sliderMoved(int position)
{
    emit sliderMoved(position*500);
}


void MainWindow::newSongPopup(){
    addSong popup = addSong();
    popup.exec();
}

void MainWindow::reloadQueue(QList<Song*> songs){
    QListWidget* queue = this->ui->queue;
    queue->clear();
    for(Song* song : songs){
        new QListWidgetItem(song->getMainArtist() + " - " + song->getTitle(), queue);
    }
    resize(minimumSizeHint());
}

