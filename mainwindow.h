#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QString>
#include <QFileDialog>
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct SystemTanks{
    //Capacidad maxima de tanques:

    double maincapacity;
    double sub1capacity;
    double sub2capacity;

    //Caudales maximos:

    double mainmaxcin;
    double mainmaxcout;

    double sub1maxcout;
    double sub2maxcout;

    //Tanque Ppal:
    double maincin;
    double maincout;
    double main_level;

    //Subtanque1:
    bool sub1enabled;
    double sub1cout;
    double sub1_level;

    //Subtanque2:
    bool sub2enabled;
    double sub2cout;
    double sub2_level;

};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QTimer timer;

    struct SystemTanks data;

public slots:
    void updateData();
    void updateTank();
    void saveTank();
    void loadTank();
    void resetTank();
};
#endif // MAINWINDOW_H
