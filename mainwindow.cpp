#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //por preferencia personal quiero un timeout cada 0.5 segundos en vez de a 1 segundo
    timer.start(500);

    connect(&timer, SIGNAL(timeout()),this,SLOT(updateTank()));

    connect(ui->actionSave, SIGNAL(triggered()),this,SLOT(saveTank()));
    connect(ui->actionLoad, SIGNAL(triggered()),this,SLOT(loadTank()));
    connect(ui->actionReset, SIGNAL(triggered()),this,SLOT(resetTank()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateData(){
    //Capacidad de tanques:
    data.maincapacity=ui->maincapacity->text().toDouble();
    ui->maintank->setMaximum(data.maincapacity);

    data.sub1capacity=ui->sub1capacity->text().toDouble();
    ui->sub1tank->setMaximum(data.sub1capacity);

    data.sub2capacity=ui->sub2capacity->text().toDouble();
    ui->sub2tank->setMaximum(data.sub2capacity);

    //Caudales maximos:

    data.mainmaxcin=ui->mainmaxdialin->text().toDouble()/100;

    data.mainmaxcout=ui->mainmaxdialout->text().toDouble()/100;

    data.sub1maxcout=ui->sub1maxdialout->text().toDouble()/100;

    data.sub2maxcout=ui->sub2maxdialout->text().toDouble()/100;

    //Tanque Ppal:
    data.maincin=(ui->maindialin->value());
    ui->mainlcdin->display(data.maincin*data.mainmaxcin);

    data.maincout=ui->maindialout->value();
    ui->mainlcdout->display(data.maincout*data.mainmaxcout);

    data.main_level=ui->maintank->value();

    //Subtanque1:
    data.sub1enabled=ui->sub1check->isChecked();
    data.sub1cout=ui->sub1dialout->value();
    ui->sub1lcdout->display(data.sub1cout*data.sub1maxcout);

    data.sub1_level=ui->sub1tank->value();

    //Subtanque2:
    data.sub2enabled=ui->sub2check->isChecked();
    data.sub2cout=ui->sub2dialout->value();
    ui->sub2lcdout->display(data.sub2cout*data.sub2maxcout);

    data.sub2_level=ui->sub2tank->value();

}

void MainWindow::saveTank() {
    QString dir = QFileDialog::getSaveFileName(this,"Save file","C:/","Data (*.dat)",nullptr);
    //parametros(puntero a mi pq ya estoy en la mainwindow, nombre de la ventana,direccion preferida, filtro de archivo, nullptr pq el usuario no podra elegir el filtro)
    if(dir.isEmpty()){
        return;//el usuario cancelo
    }
    QFile f(dir);   //creo archivo en la direccion q me dio el usuario
    if (f.open(QIODevice::WriteOnly)) { //abro atchivo modo escritura
        QDataStream out(&f);    //data stream me ayuda a mandarle los datos al archivo usando el out (parecido al cout)
        out <<data.maincapacity
            <<data.sub1capacity
            <<data.sub2capacity
            <<data.mainmaxcin
            <<data.mainmaxcout
            <<data.sub1maxcout
            <<data.sub2maxcout
            <<data.maincin
            <<data.maincout
            <<data.main_level
            <<data.sub1cout
            <<data.sub1_level
            <<data.sub2cout
            <<data.sub2_level
            <<data.sub1enabled
            <<data.sub2enabled;
        f.close();  //cierro mi archivo
    }
}

void MainWindow::loadTank(){
    QString dir = QFileDialog::getOpenFileName(this,"Save file","C:/","Data (*.dat)",nullptr);//mismos parametros q antes pq es casi la misma ventana
    if(dir.isEmpty()){
        return;
    }
    QFile f(dir);
    if (f.open(QIODevice::ReadOnly)) {
        QDataStream in(&f);
        in >>data.maincapacity  //in funciona como el out pero para recibir los datos (importante respetar el orden q puse al hacer el out)
            >>data.sub1capacity
            >>data.sub2capacity
            >>data.mainmaxcin
            >>data.mainmaxcout
            >>data.sub1maxcout
            >>data.sub2maxcout
            >>data.maincin
            >>data.maincout
            >>data.main_level
            >>data.sub1cout
            >>data.sub1_level
            >>data.sub2cout
            >>data.sub2_level
            >>data.sub1enabled
            >>data.sub2enabled;

        f.close();
    }
    //mando los datos guardados en la estructura a la mainwindow:
    ui->maincapacity->setText(QString::number(data.maincapacity));
    ui->maintank->setMaximum(data.maincapacity);
    ui->sub1capacity->setText(QString::number(data.sub1capacity));
    ui->sub1tank->setMaximum(data.sub1capacity);
    ui->sub2capacity->setText(QString::number(data.sub2capacity));
    ui->sub2tank->setMaximum(data.sub2capacity);
    ui->mainmaxdialin->setText(QString::number(data.mainmaxcin * 100));
    ui->mainmaxdialout->setText(QString::number(data.mainmaxcout * 100));
    ui->sub1maxdialout->setText(QString::number(data.sub1maxcout * 100));
    ui->sub2maxdialout->setText(QString::number(data.sub2maxcout * 100));
    ui->maindialin->setValue(data.maincin);
    ui->mainlcdin->display(data.maincin * data.mainmaxcin);
    ui->maindialout->setValue(data.maincout);
    ui->mainlcdout->display(data.maincout * data.mainmaxcout);
    ui->maintank->setValue(data.main_level);
    ui->sub1dialout->setValue(data.sub1cout);
    ui->sub1lcdout->display(data.sub1cout * data.sub1maxcout);
    ui->sub1tank->setValue(data.sub1_level);
    ui->sub2dialout->setValue(data.sub2cout);
    ui->sub2lcdout->display(data.sub2cout * data.sub2maxcout);
    ui->sub2tank->setValue(data.sub2_level);
    ui->sub1check->setChecked(data.sub1enabled);
    ui->sub2check->setChecked(data.sub2enabled);
}

void MainWindow::resetTank(){
    //reciclando el codigo anterior programo el reset q tenia ganas d poner
    ui->maincapacity->setText(QString::number(500));
    ui->maintank->setMaximum(500);
    ui->sub1capacity->setText(QString::number(250));
    ui->sub1tank->setMaximum(250);
    ui->sub2capacity->setText(QString::number(250));
    ui->sub2tank->setMaximum(250);
    ui->mainmaxdialin->setText(QString::number(25000));
    ui->mainmaxdialout->setText(QString::number(15000));
    ui->sub1maxdialout->setText(QString::number(10000));
    ui->sub2maxdialout->setText(QString::number(10000));
    ui->maindialin->setValue(0);
    ui->mainlcdin->display(0);
    ui->maindialout->setValue(0);
    ui->mainlcdout->display(0);
    ui->maintank->setValue(0);
    ui->sub1dialout->setValue(0);
    ui->sub1lcdout->display(0);
    ui->sub1tank->setValue(0);
    ui->sub2dialout->setValue(0);
    ui->sub2lcdout->display(0);
    ui->sub2tank->setValue(0);
}


void MainWindow::updateTank(){

    updateData();

    //Estado de dial de entrada ppal:

    if(ui->maintank->value()>(data.maincapacity*0.9)){
        ui->maindialin->setValue(0);
        ui->maindialin->setEnabled(false);
    }else{
        ui->maindialin->setEnabled(true);
    }

    //Estado del dial de salida ppal y distribucion de caudal:
    double k1=0,k2=0;//estos k me funcionan tanto como flags asi como constante para modificar como se distribuye el caudal de salida

    if(data.main_level<(data.maincapacity*0.1)){
        ui->maindialout->setValue(0);
        ui->maindialout->setEnabled(false);
        k1=0;
        k2=0;
    }else{
        if(ui->sub1check->isChecked() && data.sub1_level<(data.sub1capacity*0.9)){
            k1=1;
        }else{
            k1=0;
        }

        if(ui->sub2check->isChecked() && data.sub2_level<(data.sub2capacity*0.9)){
            k2=1;
        }else{
            k2=0;
        }

        if(k1==1 && k2==1){
            ui->maindialout->setEnabled(true);
            k1=0.5;
            k2=0.5;
        }else if((k1==1 && k2==0) || (k1==0 && k2==1)){
            ui->maindialout->setEnabled(true);
        } else {
            ui->maindialout->setValue(0);
            ui->maindialout->setEnabled(false);
        }
    }

    //Estado de dial de salida 1:

    if(ui->sub1tank->value()<(data.sub1capacity*0.1)){
        ui->sub1dialout->setValue(0);
        ui->sub1dialout->setEnabled(false);
    }else{
        ui->sub1dialout->setEnabled(true);
    }

    //Estado de dial de salida 2:

    if(ui->sub2tank->value()<(data.sub2capacity*0.1)){
        ui->sub2dialout->setValue(0);
        ui->sub2dialout->setEnabled(false);
    }else{
        ui->sub2dialout->setEnabled(true);
    }

    //Seteo de tanques:

    ui->maintank->setValue(data.main_level+(data.maincin*data.mainmaxcin/(2*3600))-(data.maincout*data.mainmaxcout/(2*3600))); //el dos es una correcion q realizo dado q mi timer trabaja a 500 milisegundos y no a 1000
    ui->sub1tank->setValue(data.sub1_level+(k1*data.maincout*data.mainmaxcout/(2*3600))-(data.sub1cout*data.sub1maxcout/(2*3600)));
    ui->sub2tank->setValue(data.sub2_level+(k2*data.maincout*data.mainmaxcout/(2*3600))-(data.sub2cout*data.sub2maxcout/(2*3600)));
}
