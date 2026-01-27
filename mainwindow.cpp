#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDir>
#include <QDebug>
#include <QRunnable>
#include <QThreadPool>
#include <QTimer>
#include <FileProcessor.h>
#include <qatomic.h>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowFlags(windowFlags() & ~Qt::WindowMinMaxButtonsHint);
    ui->progressBar->hide();
    ui->progress->hide();
    ui->lcdNumber->display("00:00:00");
    ui->lcdNumber->hide();


    connect(ui->pushButton,&QPushButton::clicked,this, &MainWindow::onPushButtonClicked);
}

QVector<QPair<QString, qint64>> filesResolver(const QString& maskInput);

void MainWindow::onPushButtonClicked()
{
    QString hexStr = ui->key->text();
    QRegularExpression hexRegex("^[0-9a-fA-F]{16}$");
    if (hexStr.length() != 16 || !hexRegex.match(hexStr).hasMatch())
    {
        QMessageBox::warning(this, tr("Ключ"), tr("Введен неправильный ключ.\n"),
                              QMessageBox::Ok);
        return;
    }

    QByteArray xorKey = QByteArray::fromHex(hexStr.toLatin1());
    bool modify = ui->repeatRadioButton_mod->isChecked();
    bool deleteChecked = ui->deleteInput->isChecked();
    bool isTimerChecked = ui->timerRadioButton_timer->isChecked();
    QString outputPath = ui->savePath->text();

    const qint64 chunkSize = 256*1024;

    if (isTimerChecked)
    {
        if (!m_timer)
        {
            m_timer = new QTimer(this);
            connect(m_timer, &QTimer::timeout, this,
            [this,outputPath, deleteChecked, modify, xorKey, chunkSize]
            {
                startProcess(outputPath, deleteChecked, modify, xorKey, chunkSize);
            });
            m_updateTimer = new QTimer(this);
            ui->lcdNumber->show();
            ui->lcdNumber->setDigitCount(8);

            connect(m_updateTimer, &QTimer::timeout, this,
            [this]
            {
                int msecs = m_timer->remainingTime();
                QTime time = QTime::fromMSecsSinceStartOfDay(msecs+999);
                ui->lcdNumber->display(time.toString("hh:mm:ss"));
            });
        }

        QTime time = ui->timeEdit->time();
        qint64 msecs = time.hour()*3600000 + time.minute()*60000 + time.second()*1000;
        m_timer->setSingleShot(true);
        m_timer->start(msecs);
        m_updateTimer->start(100);
        return;
    }

    startProcess(outputPath, deleteChecked, modify, xorKey, chunkSize);
}

void MainWindow::startProcess(const QString& outputPath, bool deleteChecked, bool modify, const QByteArray& xorKey, const qint64& chunkSize)
{
    ui->lcdNumber->hide();
    auto files = filesResolver(ui->maskInput->text());
    if (files.empty()) return;
    for (int i = 0; i < files.size(); i++)
    {
        if (QFile(files[i].first).size() == 0)
            files.remove(i);
    }

    ui->progressBar->show();
    ui->progress->show();
    QDir outputDir(outputPath);
    if (!outputDir.exists()) outputDir.mkpath(".");

    FileProcessor* processor = new FileProcessor(this);
    connect(processor, &FileProcessor::progressUpdated,
            ui->progressBar, &QProgressBar::setValue);

    connect(processor, &FileProcessor::fileFinished, this,
        [deleteChecked] (QString filename)
        {
            if (deleteChecked)
            {
                QFile::remove(filename);
            }
        }
    );
    processor->processFiles(files,outputDir,modify, xorKey, chunkSize);

    connect(processor, &FileProcessor::finished, this,
        [this] ()
        {
            ui->progressBar->hide();
            ui->progress->hide();
            if (m_timer)
            m_timer->start();
            ui->lcdNumber->show();
        }
    );
}

MainWindow::~MainWindow()
{
    delete ui;
}

QVector<QPair<QString, qint64>> filesResolver(const QString& maskInput)
{
    QVector<QPair<QString, qint64>> files;
    QStringList masks = maskInput.split(", ");
    QVector<QRegularExpression> regexps;

    for (auto& mask : masks)
        regexps.emplace_back(QRegularExpression::wildcardToRegularExpression(mask));

    const QFileInfoList entries =
        QDir::current().entryInfoList(QDir::Files, QDir::Name);

    for (const QFileInfo &info : entries) {
        if (info.fileName() != "xor-obfuscator.exe")
            for (auto& regexp : regexps)
                if (regexp.match(info.fileName()).hasMatch())
                    files.append({info.fileName(), info.size()});
    }

    for (auto& file : files)
    {
        qDebug() << file.first << " " << file.second;
    }

    return files;
}

