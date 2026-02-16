#ifndef ADDSONG_H
#define ADDSONG_H

#include <QDialog>

namespace Ui {
class addSong;
}

class addSong : public QDialog
{
    Q_OBJECT

public:
    explicit addSong(QWidget *parent = nullptr);
    ~addSong();

private slots:
    void on_openBrowser_clicked();

private:
    Ui::addSong *ui;
};

#endif // ADDSONG_H
