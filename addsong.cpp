#include "addsong.h"
#include "ui_addsong.h"
#include <QFileDialog>

addSong::addSong(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addSong)
{
    ui->setupUi(this);
}

addSong::~addSong()
{
    delete ui;
}

void addSong::on_openBrowser_clicked()
{
    QFileDialog fileDialog = QFileDialog(this);
    fileDialog.exec();
}

