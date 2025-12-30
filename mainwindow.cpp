#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QProcess>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    updateProxyStatus(); // проверяем состояние при запуске
}

MainWindow::~MainWindow()
{
    delete ui; // не завершаем процесс, прокси должен работать после закрытия
}

void MainWindow::on_startProxy_clicked()
{
    QString program = "opera-proxy"; // путь к вашему бинарнику
    QStringList arguments;
    // arguments << "--port=8080"; // при необходимости

    bool started = QProcess::startDetached(program, arguments);
    if(started) {
        ui->labelStatus->setText("Прокси запущен");
        ui->labelStatus->setStyleSheet("color: green;");
    } else {
        ui->labelStatus->setText("Ошибка запуска");
        ui->labelStatus->setStyleSheet("color: red;");
    }
}

void MainWindow::on_stopProxy_clicked()
{
    // убиваем процесс opera-proxy через pkill
    QProcess::execute("pkill", QStringList() << "opera-proxy");
    ui->labelStatus->setText("Прокси не запущен");
    ui->labelStatus->setStyleSheet("color: red;");
}

void MainWindow::updateProxyStatus()
{
    // проверяем через pgrep, работает на FreeBSD
    QProcess check;
    check.start("pgrep", QStringList() << "opera-proxy");
    check.waitForFinished(500);
    QString output = check.readAllStandardOutput();

    if(!output.isEmpty()) {
        ui->labelStatus->setText("Прокси запущен");
        ui->labelStatus->setStyleSheet("color: green;");
    } else {
        ui->labelStatus->setText("Прокси не запущен");
        ui->labelStatus->setStyleSheet("color: red;");
    }
}
