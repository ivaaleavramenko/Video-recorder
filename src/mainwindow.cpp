#include "mainwindow.h"


#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QRadioButton>

#include <QLabel>
#include <QSlider>
#include <QComboBox>
#include <QPushButton>
#include <QCheckBox>
#include <QListWidget>

#include <QTimer>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QMessageBox>
#include <QFileDialog>

using namespace cv;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , videoCapture(nullptr)
    , videoWriter(nullptr)
    , timer(nullptr)
    , videoLabel(nullptr)
    , isRecording(false)
    , recordCounter(0)
    , saveDirectory(QDir::homePath())
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout    = new QVBoxLayout(centralWidget);
    QHBoxLayout *contentLayout = new QHBoxLayout();
    
    QWidget *videoContainer    = new QWidget();
    QVBoxLayout *videoLayout   = new QVBoxLayout(videoContainer);
    

    videoLabel = new QLabel();
    videoLabel->setMinimumSize(640, 480);
    videoLabel->setStyleSheet("QLabel { background-color: black; border: 2px solid gray; border-radius: 5px; }");
    videoLabel->setAlignment(Qt::AlignCenter);
    videoLabel->setText("Initializing camera...");
    
    videoLayout->addWidget(videoLabel);
    
    QHBoxLayout *infoLayout = new QHBoxLayout();
    resolutionLabel = new QLabel("Resolution: 640x480");
    fpsLabel = new QLabel("FPS: 30");
    
    infoLayout->addWidget(resolutionLabel);
    infoLayout->addStretch();
    infoLayout->addWidget(fpsLabel);
    
    videoLayout->addLayout(infoLayout);
    
    QWidget *settingsPanel = new QWidget();
    settingsPanel->setMaximumWidth(350);
    QVBoxLayout *settingsLayout = new QVBoxLayout(settingsPanel);
    
    QGroupBox *sourceGroup = new QGroupBox("Video Source");
    QVBoxLayout *sourceLayout = new QVBoxLayout(sourceGroup);
    
    cameraRadio = new QRadioButton("QCAMERA");
    fileRadio = new QRadioButton("OFFILE");
    audioInputRadio = new QRadioButton("Audio-Input");
    
    cameraRadio->setChecked(true);
    
    sourceLayout->addWidget(cameraRadio);
    sourceLayout->addWidget(fileRadio);
    sourceLayout->addWidget(audioInputRadio);
    

    cameraComboBox = new QComboBox();
    cameraComboBox->addItem("Camera 0 (Default)");
    cameraComboBox->addItem("Camera 1");
    cameraComboBox->addItem("Camera 2");
    sourceLayout->addWidget(new QLabel("Select Camera:"));
    sourceLayout->addWidget(cameraComboBox);
    
    QGroupBox *settingsGroup = new QGroupBox("Camera Settings");
    QGridLayout *settingsGrid = new QGridLayout(settingsGroup);
    
    exposureLabel = new QLabel("Exposure: 0.04");
    exposureSlider = new QSlider(Qt::Horizontal);
    exposureSlider->setRange(-100, 100);
    exposureSlider->setValue(4);
    

    gainLabel = new QLabel("Gain: 1.7");
    gainSlider = new QSlider(Qt::Horizontal);
    gainSlider->setRange(0, 200);
    gainSlider->setValue(170);
    
    settingsGrid->addWidget(new QLabel("Exposure:"), 0, 0);
    settingsGrid->addWidget(exposureSlider, 0, 1);
    settingsGrid->addWidget(exposureLabel, 0, 2);
    
    settingsGrid->addWidget(new QLabel("Gain:"), 1, 0);
    settingsGrid->addWidget(gainSlider, 1, 1);
    settingsGrid->addWidget(gainLabel, 1, 2);
    

    QGroupBox *filtersGroup = new QGroupBox("Video Filters");
    QVBoxLayout *filtersLayout = new QVBoxLayout(filtersGroup);
    
    filtersList = new QListWidget();
    filtersList->setMaximumHeight(120);
    
    QHBoxLayout *addFilterLayout = new QHBoxLayout();
    availableFiltersCombo = new QComboBox();
    availableFiltersCombo->addItems({"Gaussian Blur", "Edge Detection", "Sepia", "Grayscale", 
                                   "Brightness", "Contrast", "Sharpen", "Emboss"});
    
    addFilterButton = new QPushButton("Add");
    removeFilterButton = new QPushButton("Remove");
    

    addFilterLayout->addWidget(availableFiltersCombo);
    addFilterLayout->addWidget(addFilterButton);
    addFilterLayout->addWidget(removeFilterButton);
    
    filtersLayout->addWidget(new QLabel("Active Filters:"));
    filtersLayout->addWidget(filtersList);
    filtersLayout->addLayout(addFilterLayout);
    
    QGroupBox *parametersGroup = new QGroupBox("Filter Parameters");
    QVBoxLayout *paramsLayout = new QVBoxLayout(parametersGroup);
    
    QHBoxLayout *param1Layout = new QHBoxLayout();
    param1Label = new QLabel("Radius: 5");
    param1Slider = new QSlider(Qt::Horizontal);
    param1Slider->setRange(1, 20);
    param1Slider->setValue(5);
    param1Layout->addWidget(new QLabel("Radius:"));
    param1Layout->addWidget(param1Slider);
    param1Layout->addWidget(param1Label);
    

    QHBoxLayout *param2Layout = new QHBoxLayout();
    param2Label = new QLabel("Intensity: 8");
    param2Slider = new QSlider(Qt::Horizontal);
    param2Slider->setRange(1, 15);
    param2Slider->setValue(8);
    param2Layout->addWidget(new QLabel("Intensity:"));
    param2Layout->addWidget(param2Slider);
    param2Layout->addWidget(param2Label);
    

    QHBoxLayout *param3Layout = new QHBoxLayout();
    param3Label = new QLabel("Threshold: 4");
    param3Slider = new QSlider(Qt::Horizontal);
    param3Slider->setRange(0, 10);
    param3Slider->setValue(4);
    param3Layout->addWidget(new QLabel("Threshold:"));
    param3Layout->addWidget(param3Slider);
    param3Layout->addWidget(param3Label);
    
    paramsLayout->addLayout(param1Layout);
    paramsLayout->addLayout(param2Layout);
    paramsLayout->addLayout(param3Layout);
    
    QGroupBox *recordGroup    = new QGroupBox("Video Recording");
    QHBoxLayout *recordLayout = new QHBoxLayout(recordGroup);
    
    recordButton = new QPushButton("Start Recording");
    stopButton   = new QPushButton("Stop Recording");


    recordButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; }");
    stopButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-weight: bold; }");
    
    stopButton->setEnabled(false);
    
    recordLayout->addWidget(recordButton);
    recordLayout->addWidget(stopButton);
    
    interopCheckbox = new QCheckBox("Interoper");
    interopCheckbox->setChecked(true);
    
    settingsLayout->addWidget(sourceGroup);
    settingsLayout->addWidget(settingsGroup);
    settingsLayout->addWidget(filtersGroup);
    settingsLayout->addWidget(parametersGroup);
    settingsLayout->addWidget(recordGroup);
    settingsLayout->addWidget(interopCheckbox);
    settingsLayout->addStretch();
    

    contentLayout->addWidget(videoContainer, 4);
    contentLayout->addWidget(settingsPanel, 1);
    
    mainLayout->addLayout(contentLayout);
    
    connect(cameraComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onCameraSelected);
    connect(exposureSlider, &QSlider::valueChanged, 
            this, &MainWindow::onExposureChanged);
    connect(gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainChanged);
    connect(addFilterButton, &QPushButton::clicked, 
            this, &MainWindow::onAddFilterClicked);
    connect(removeFilterButton, &QPushButton::clicked, 
            this, &MainWindow::onRemoveFilterClicked);
    connect(filtersList, &QListWidget::itemSelectionChanged, 
            this, &MainWindow::onFilterSelected);
    connect(param1Slider, &QSlider::valueChanged, 
            this, &MainWindow::onParameterChanged);
    connect(param2Slider, &QSlider::valueChanged, 
            this, &MainWindow::onParameterChanged);
    connect(param3Slider, &QSlider::valueChanged, 
            this, &MainWindow::onParameterChanged);
    connect(recordButton, &QPushButton::clicked, 
            this, &MainWindow::onRecordButtonClicked);
    connect(stopButton, &QPushButton::clicked, 
            this, &MainWindow::onStopButtonClicked);
    
    setWindowTitle("Video Camera Interface with Recording");
    setMinimumSize(1000, 700);
    
    setupCamera();
}


MainWindow::~MainWindow()
{
    if (isRecording)
        stopRecording();
    
    if (timer) {
        timer->stop();
        delete timer;
    }
    if (videoCapture) {
        videoCapture->release();
        delete videoCapture;
    }
}


QString MainWindow::getSaveDirectory()
{
    QString dir = QFileDialog::getExistingDirectory(
        this,
        "Select Folder to Save Video",
        saveDirectory,
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
    );
    
    if (!dir.isEmpty())
        saveDirectory = dir;
    
    return dir;
}


void MainWindow::setupCamera()
{
    videoCapture = new VideoCapture(0);
    
    if (!videoCapture->isOpened()) {
        videoLabel->setText("Error: Cannot open camera");
        return;
    }
    
    videoCapture->set(CAP_PROP_FRAME_WIDTH, 640);
    videoCapture->set(CAP_PROP_FRAME_HEIGHT, 480);
    
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateFrame);
    timer->start(33);
    
    videoLabel->setText("Camera started successfully");
}




void MainWindow::updateFrame()
{
    if (!videoCapture || !videoCapture->isOpened())
        return;
    
    Mat frame;
    *videoCapture >> frame;
    
    if (frame.empty())
        return;
    
    Mat processedFrame = frame.clone();
    
    for (int i = 0; i < filtersList->count(); ++i) {
        QString filterName = filtersList->item(i)->text();
        
        if (filterName == "Gaussian Blur") {
            GaussianBlur(processedFrame, processedFrame, 
                        Size(param1Slider->value() * 2 + 1, param1Slider->value() * 2 + 1), 
                        0);
        }
        else if (filterName == "Grayscale") {
            cvtColor(processedFrame, processedFrame, COLOR_BGR2GRAY);
            cvtColor(processedFrame, processedFrame, COLOR_GRAY2BGR);
        }
        else if (filterName == "Edge Detection") {
            Mat edges;
            cvtColor(processedFrame, edges, COLOR_BGR2GRAY);
            Canny(edges, edges, param2Slider->value() * 10, param3Slider->value() * 30);
            cvtColor(edges, processedFrame, COLOR_GRAY2BGR);
        }
        else if (filterName == "Brightness") {
            processedFrame.convertTo(processedFrame, -1, 1, param2Slider->value());
        }
        else if (filterName == "Contrast") {
            processedFrame.convertTo(processedFrame, -1, param1Slider->value() * 0.1 + 1, 0);
        }
    }
    
    if (isRecording && videoWriter && videoWriter->isOpened()) {
        *videoWriter << processedFrame;
    }
    
    QImage qimage = cvMatToQImage(processedFrame);
    if (!qimage.isNull()) {
        QPixmap pixmap = QPixmap::fromImage(qimage);
        videoLabel->setPixmap(pixmap.scaled(
            videoLabel->width(), 
            videoLabel->height(), 
            Qt::KeepAspectRatio, 
            Qt::FastTransformation
        ));
    }
}

void MainWindow::onRecordButtonClicked()
{
    startRecording();
}

void MainWindow::onStopButtonClicked()
{
    stopRecording();
}


void MainWindow::startRecording()
{
    if (!videoCapture || !videoCapture->isOpened()) {
        qDebug() << "Cannot start recording: camera not available";
        return;
    }
    
    QString saveDir = getSaveDirectory();
    if (saveDir.isEmpty()) {
        qDebug() << "User canceled folder selection";
        return;
    }
    
    QDir dir(saveDir);
    if (!dir.exists()) {
        QMessageBox::warning(this, "Error", "Selected directory does not exist!");
        return;
    }
    
    QFile testFile(saveDir + "/test_write.tmp");
    if (!testFile.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Error", "No write permission in selected directory!");
        return;
    }
    testFile.remove();
    
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss");
    currentVideoFile = QString("%1/video_%2.avi").arg(saveDir).arg(timestamp);
    
    double fps = videoCapture->get(CAP_PROP_FPS);
    if (fps <= 0) fps = 30.0;
    
    int width = videoCapture->get(CAP_PROP_FRAME_WIDTH);
    int height = videoCapture->get(CAP_PROP_FRAME_HEIGHT);
    
    videoWriter = new VideoWriter(
        currentVideoFile.toStdString(),
        VideoWriter::fourcc('M','J','P','G'),
        fps,
        Size(width, height)
    );
    
    if (!videoWriter->isOpened()) {
        QMessageBox::warning(this, "Error", 
            QString("Cannot create video file:\n%1\n\nCheck available disk space and permissions.")
            .arg(currentVideoFile));
        delete videoWriter;
        videoWriter = nullptr;
        return;
    }
    
    isRecording = true;
    recordCounter = 0;
    
    recordButton->setEnabled(false);
    stopButton->setEnabled(true);
    recordButton->setText("Recording...");
    
    qDebug() << "Started recording to:" << currentVideoFile;
    videoLabel->setText(QString("Recording to: %1").arg(QFileInfo(currentVideoFile).fileName()));
}


void MainWindow::stopRecording()
{
    if (!isRecording || !videoWriter) {
        return;
    }
    
    videoWriter->release();
    delete videoWriter;
    videoWriter = nullptr;
    
    isRecording = false;
    

    recordButton->setEnabled(true);
    stopButton->setEnabled(false);
    recordButton->setText("Start Recording");
    
    qDebug() << "Stopped recording. File saved as:" << currentVideoFile;
    videoLabel->setText(QString("Recording stopped. Saved as: %1").arg(currentVideoFile));
    

    QTimer::singleShot(3000, this, [this]() {
        if (!isRecording) {
            videoLabel->setText("Camera preview");
        }
    });
}



QImage MainWindow::cvMatToQImage(const Mat &mat)
{
    try {
        if (mat.empty()) {
            return QImage();
        }
        
        if (mat.type() == CV_8UC1) {
            QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8);
            return image.copy();
        }
        else if (mat.type() == CV_8UC3) {
            Mat rgb;
            cvtColor(mat, rgb, COLOR_BGR2RGB);
            QImage image(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888);
            return image.copy();
        }
        else if (mat.type() == CV_8UC4) {
            QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_ARGB32);
            return image.copy();
        }
        else {
            Mat converted;
            mat.convertTo(converted, CV_8UC3);
            return cvMatToQImage(converted);
        }
    }
    catch (const Exception& e) {
        qDebug() << "OpenCV exception in cvMatToQImage:" << e.what();
        return QImage();
    }
}


void MainWindow::onCameraSelected(int index)
{
    if (isRecording) {
        stopRecording();
    }
    
    if (videoCapture) {
        timer->stop();
        videoCapture->release();
        delete videoCapture;
    }
    
    videoCapture = new VideoCapture(index);
    
    if (videoCapture->isOpened()) {
        timer->start(33);
        videoLabel->setText(QString("Switched to camera %1").arg(index));
    } else {
        videoLabel->setText(QString("Error: Cannot open camera %1").arg(index));
    }
}


void MainWindow::onExposureChanged(int value)
{
    double exposureValue = value / 100.0;
    exposureLabel->setText(QString("Exposure: %1").arg(exposureValue, 0, 'f', 2));
    
    if (videoCapture && videoCapture->isOpened()) {
        videoCapture->set(CAP_PROP_EXPOSURE, exposureValue);
    }
}

void MainWindow::onGainChanged(int value)
{
    double gainValue = value / 100.0;
    gainLabel->setText(QString("Gain: %1").arg(gainValue, 0, 'f', 1));
    
    if (videoCapture && videoCapture->isOpened()) {
        videoCapture->set(CAP_PROP_GAIN, gainValue);
    }
}

void MainWindow::onAddFilterClicked()
{
    QString filterName = availableFiltersCombo->currentText();
    if (!filterName.isEmpty()) {
        filtersList->addItem(filterName);
    }
}

void MainWindow::onRemoveFilterClicked()
{
    QList<QListWidgetItem*> items = filtersList->selectedItems();
    for (QListWidgetItem *item : items) {
        delete item;
    }
}


void MainWindow::onFilterSelected()
{
    updateFilterParameters();
}


void MainWindow::onParameterChanged(int value)
{
    Q_UNUSED(value)
    updateFilterParameters();
}


void MainWindow::updateFilterParameters()
{
    param1Label->setText(QString("Radius: %1").arg(param1Slider->value()));
    param2Label->setText(QString("Intensity: %1").arg(param2Slider->value()));
    param3Label->setText(QString("Threshold: %1").arg(param3Slider->value()));
}
