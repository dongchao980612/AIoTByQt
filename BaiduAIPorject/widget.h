#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QDebug>

// 摄像头设置
#include <QCamera>
#include <QCameraViewfinder>
#include <QCameraImageCapture>

// 布局
#include <QStatusBar>
#include <QLabel>
#include <QPushButton>
#include <QTextBrowser>
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>

#define MAINWIN_H 1200
#define MAINWIN_W 700


QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
public slots:
    void imageCaptured_slot(int id, const QImage &preview);
private:
    Ui::Widget *ui;

    // 摄像头设置
    QCamera *m_camera;
    QCameraViewfinder *m_viewfinder;
    QCameraImageCapture *m_imageCapture;

    // 布局
    // UI Components
    QCamera *currentCamera;
    QVideoWidget *cameraView;
    QComboBox *cameraSelector;
    QPushButton *sendRequestBtn;
    QTextEdit *resultDisplay;
    QLabel *statusIndicator;
    QStatusBar* statusBar;

    // Layouts
    QHBoxLayout *mainLayout;
    QVBoxLayout *leftLayout;
    QVBoxLayout *rightLayout;

    void  Set_Camera();
    void setupUI();

};
#endif // WIDGET_H
