#include "MainWindow.h"

#include <QFileDialog>
#include <QLabel>
#include <QMenuBar>
#include <QStatusBar>
#include <QString>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}

namespace {

QString versionString(unsigned v)
{
    return QStringLiteral("%1.%2.%3")
        .arg(AV_VERSION_MAJOR(v))
        .arg(AV_VERSION_MINOR(v))
        .arg(AV_VERSION_MICRO(v));
}

QString ffmpegVersions()
{
    return QStringLiteral("libavformat %1 | libavcodec %2 | libavutil %3 | libswscale %4")
        .arg(versionString(avformat_version()),
             versionString(avcodec_version()),
             versionString(avutil_version()),
             versionString(swscale_version()));
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("GitHub11 - Qt6 + FFmpeg"));
    resize(800, 500);

    m_infoLabel = new QLabel(tr("File > Open... to inspect a media file."), this);
    m_infoLabel->setAlignment(Qt::AlignCenter);
    m_infoLabel->setWordWrap(true);
    m_infoLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    setCentralWidget(m_infoLabel);

    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
    QAction *openAction = fileMenu->addAction(tr("&Open..."), this, &MainWindow::openFile);
    openAction->setShortcut(QKeySequence::Open);
    fileMenu->addSeparator();
    QAction *quitAction = fileMenu->addAction(tr("&Quit"), this, &QWidget::close);
    quitAction->setShortcut(QKeySequence::Quit);

    statusBar()->showMessage(ffmpegVersions());
}

void MainWindow::openFile()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Open media file"));
    if (path.isEmpty())
        return;

    AVFormatContext *fmt = nullptr;
    const QByteArray encoded = path.toUtf8();
    int ret = avformat_open_input(&fmt, encoded.constData(), nullptr, nullptr);
    if (ret < 0) {
        char err[AV_ERROR_MAX_STRING_SIZE] = {};
        av_strerror(ret, err, sizeof(err));
        m_infoLabel->setText(tr("Failed to open file:\n%1").arg(QString::fromUtf8(err)));
        return;
    }

    ret = avformat_find_stream_info(fmt, nullptr);
    QString text = tr("File: %1\nFormat: %2\n")
                       .arg(path, QString::fromUtf8(fmt->iformat->long_name));
    if (ret < 0) {
        char err[AV_ERROR_MAX_STRING_SIZE] = {};
        av_strerror(ret, err, sizeof(err));
        text += tr("Could not read stream information: %1\n").arg(QString::fromUtf8(err));
    } else {
        if (fmt->duration != AV_NOPTS_VALUE)
            text += tr("Duration: %1 s\n").arg(double(fmt->duration) / AV_TIME_BASE, 0, 'f', 2);
        text += tr("Streams: %1\n").arg(fmt->nb_streams);
        for (unsigned i = 0; i < fmt->nb_streams; ++i) {
            const AVCodecParameters *par = fmt->streams[i]->codecpar;
            const char *type = av_get_media_type_string(par->codec_type);
            text += tr("  #%1 %2: %3")
                        .arg(i)
                        .arg(QString::fromUtf8(type ? type : "unknown"),
                             QString::fromUtf8(avcodec_get_name(par->codec_id)));
            if (par->codec_type == AVMEDIA_TYPE_VIDEO)
                text += QStringLiteral(" %1x%2").arg(par->width).arg(par->height);
            text += QLatin1Char('\n');
        }
    }

    avformat_close_input(&fmt);
    m_infoLabel->setText(text);
}
