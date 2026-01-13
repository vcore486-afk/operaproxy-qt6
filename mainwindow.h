#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QProcess>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_startProxy_clicked();
    void on_stopProxy_clicked();
    void on_startipfw_clicked();
    void on_stopipfw_clicked();
    void  checkServiceStatus();

private:
    Ui::MainWindow *ui;
    void startLogMonitor();
    QProcess *logProcess = nullptr;
    void updateProxyStatus(); // проверка состояния прокси
};

#endif // MAINWINDOW_H
