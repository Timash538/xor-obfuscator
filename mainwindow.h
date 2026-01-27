#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

private slots:
    void onPushButtonClicked();
    void startProcess(const QString& outputPath, bool deleteChecked, bool modify, const QByteArray& xorKey, const qint64& chunkSize);

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QTimer* m_timer = nullptr;
    QTimer* m_updateTimer = nullptr;
};
#endif // MAINWINDOW_H
