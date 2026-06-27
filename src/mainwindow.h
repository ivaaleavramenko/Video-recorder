#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QTimer>
#include <QImage>

namespace cv {
    class VideoCapture;
    class VideoWriter;
    class Mat;
}

class QRadioButton;
class QComboBox;
class QSlider;
class QListWidget;
class QPushButton;
class QCheckBox;
class QGroupBox;
class QMessageBox;
class QFileDialog;


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onCameraSelected(int index);
    void onExposureChanged(int value);
    void onGainChanged(int value);
    void onAddFilterClicked();
    void onRemoveFilterClicked();
    void onFilterSelected();
    void onParameterChanged(int value);
    void onRecordButtonClicked();
    void onStopButtonClicked();
    void updateFrame();

private:
    void setupCamera();
    void updateFilterParameters();
    QImage cvMatToQImage(const cv::Mat &mat);
    void startRecording();
    void stopRecording();
    QString getSaveDirectory();
    

    cv::VideoCapture        *videoCapture;
    cv::VideoWriter         *videoWriter;
    QTimer                  *timer;
    QLabel                  *videoLabel;
    
    QRadioButton        *cameraRadio;
    QRadioButton        *fileRadio;
    QRadioButton        *audioInputRadio;
    
    QComboBox           *cameraComboBox;
    
    QLabel              *exposureLabel;
    QSlider             *exposureSlider;
    QLabel              *gainLabel;
    QSlider             *gainSlider;
    
    QLabel              *resolutionLabel;
    QLabel              *fpsLabel;
    
    QListWidget         *filtersList;
    QComboBox           *availableFiltersCombo;
    QPushButton         *addFilterButton;
    QPushButton         *removeFilterButton;
    
    QLabel              *param1Label;
    QSlider             *param1Slider;
    QLabel              *param2Label;
    QSlider             *param2Slider;
    QLabel              *param3Label;
    QSlider             *param3Slider;
    

    QPushButton         *recordButton;
    QPushButton         *stopButton;
    
    QCheckBox           *interopCheckbox;

    bool isRecording;
    int recordCounter;
    QString currentVideoFile;
    QString saveDirectory;
};

#endif // MAINWINDOW_H
