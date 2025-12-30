#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QProcess>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    updateProxyStatus(); // проверяем состояние при запуске
    QProcess check;
    check.start("pgrep", QStringList() << "opera-proxy");
    check.waitForFinished(300);

    if (!check.readAllStandardOutput().isEmpty()) {
        startLogMonitor();
    }
}

MainWindow::~MainWindow()
{
    delete ui; // не завершаем процесс, прокси должен работать после закрытия
}

void MainWindow::on_startProxy_clicked()
{
      QString cmd =
        "opera-proxy >> /tmp/opera-proxy.log 2>&1";

    bool started = QProcess::startDetached(
        "/bin/sh",
        {"-c", cmd}
    );

    if(started) {
        ui->labelStatus->setText("Прокси запущен");
        ui->labelStatus->setStyleSheet("color: green;");
        startLogMonitor();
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
        ui->monitorStatus->setText("Прокси запущен");
    } else {
        ui->labelStatus->setText("Прокси не запущен");
        ui->labelStatus->setStyleSheet("color: red;");
        ui->monitorStatus->setText("Прокси не запущен");
    }
}

void MainWindow::startLogMonitor()
{
    if (logProcess)
        return;

    logProcess = new QProcess(this);

    connect(logProcess, &QProcess::readyReadStandardOutput,
            this, [this]() {

        QString text = QString::fromUtf8(
            logProcess->readAllStandardOutput());

        for (const QString &line :
             text.split('\n', Qt::SkipEmptyParts)) {

            ui->proxyLog->append(line);
        }
    });

    logProcess->start("/usr/bin/tail",
                      {"-F", "/tmp/opera-proxy.log"});
}
