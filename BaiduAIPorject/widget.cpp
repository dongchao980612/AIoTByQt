#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setWindowTitle("基于BaiduAi的人脸检测系统");
    this->setMinimumSize(1024, 768);
    // 创建状态栏（QWidget没有内置状态栏，需要手动添加）
    statusBar = new QStatusBar(this);
    statusBar->showMessage("就绪");


    Set_Camera();
    setupUI();



}

Widget::~Widget()
{
    delete ui;
}
void Widget::imageCaptured_slot(int id, const QImage &preview){
    qDebug()<<id<<""<<preview.size()<<endl;
}

void Widget::Set_Camera()
{
    // 设置摄像头功能
    m_camera = new QCamera;
    m_viewfinder = new QCameraViewfinder;
    m_imageCapture = new QCameraImageCapture(m_camera);

    m_viewfinder->show();


    m_camera->setViewfinder(m_viewfinder);
    m_camera->setCaptureMode(QCamera::CaptureStillImage); // 静态图片


    m_imageCapture->setCaptureDestination(QCameraImageCapture::CaptureToBuffer);

    m_camera->start();

    connect(m_imageCapture, &QCameraImageCapture::imageCaptured, this, &Widget::imageCaptured_slot);
}

void Widget::setupUI()
{
    // 主布局 - 垂直布局，用于放置主要内容和状态栏
    QVBoxLayout *mainContainer = new QVBoxLayout(this);
    mainContainer->setContentsMargins(0, 0, 0, 0);

    // 主要内容区域布局
    mainLayout = new QHBoxLayout();
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // 左侧区域 - 摄像头视图和控制
    leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(15);

    // 摄像头视图框架
    QFrame *cameraFrame = new QFrame();
    cameraFrame->setFrameShape(QFrame::StyledPanel);
    cameraFrame->setFrameShadow(QFrame::Raised);
    cameraFrame->setStyleSheet("QFrame { border: 1px solid #ccc; border-radius: 8px; "
                              "background-color: #f5f5f5; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }");

    QVBoxLayout *cameraFrameLayout = new QVBoxLayout(cameraFrame);
    // 初始化m_viewfinder作为摄像头视图
    // m_viewfinder = new QVideoWidget();
    // m_viewfinder->setStyleSheet("background-color: #000; border-radius: 4px;");
    cameraFrameLayout->addWidget(m_viewfinder);
    cameraFrameLayout->setContentsMargins(10, 10, 10, 10);

    leftLayout->addWidget(cameraFrame, 8); // 占左侧区域的80%

    // 摄像头选择器
    QHBoxLayout *cameraSelectLayout = new QHBoxLayout();
    QLabel *cameraLabel = new QLabel("选择摄像头:");
    cameraLabel->setStyleSheet("font-weight: bold;");
    cameraSelector = new QComboBox();
    cameraSelector->setStyleSheet("padding: 5px; border-radius: 4px; border: 1px solid #ccc;");
    // connect(cameraSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),this, &FaceDetectionUI::onCameraSelected);

    cameraSelectLayout->addWidget(cameraLabel);
    cameraSelectLayout->addWidget(cameraSelector, 1);
    leftLayout->addLayout(cameraSelectLayout);

    // 发送请求按钮
    sendRequestBtn = new QPushButton("发送人脸检测请求");
    sendRequestBtn->setStyleSheet("QPushButton { background-color: #2196F3; color: white; "
                                 "padding: 10px; border-radius: 4px; border: none; }"
                                 "QPushButton:hover { background-color: #0b7dda; }"
                                 "QPushButton:pressed { background-color: #0a69b7; }");
    sendRequestBtn->setMinimumHeight(40);
    // connect(sendRequestBtn, &QPushButton::clicked, this, &FaceDetectionUI::onSendRequestClicked);
    leftLayout->addWidget(sendRequestBtn);

    leftLayout->addStretch(1);
    mainLayout->addLayout(leftLayout, 6); // 占主区域的60%

    // 右侧区域 - 结果显示
    rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(15);

    // 结果分组框
    QGroupBox *resultsGroup = new QGroupBox("检测结果");
    resultsGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 14px; "
                               "border: 1px solid #ccc; border-radius: 8px; "
                               "margin-top: 10px; padding: 10px; }"
                               "QGroupBox::title { subcontrol-origin: margin; "
                               "left: 10px; padding: 0 5px 0 5px; }");

    QVBoxLayout *resultsLayout = new QVBoxLayout(resultsGroup);

    // 结果显示区域
    resultDisplay = new QTextEdit();
    resultDisplay->setReadOnly(true);
    resultDisplay->setStyleSheet("QTextEdit { border: 1px solid #ddd; border-radius: 4px; "
                                "background-color: white; padding: 8px; }");
    resultsLayout->addWidget(resultDisplay);

    // 状态指示器
    QHBoxLayout *statusLayout = new QHBoxLayout();
    QLabel *statusLabel = new QLabel("状态:");
    statusIndicator = new QLabel("未连接");
    statusIndicator->setStyleSheet("color: #f44336; font-weight: bold;");

    statusLayout->addWidget(statusLabel);
    statusLayout->addWidget(statusIndicator);
    statusLayout->addStretch(1);
    resultsLayout->addLayout(statusLayout);

    rightLayout->addWidget(resultsGroup, 1);

    mainLayout->addLayout(rightLayout, 4); // 占主区域的40%

    // 将主布局添加到容器布局
    mainContainer->addLayout(mainLayout);
    // 添加状态栏到容器布局底部
    mainContainer->addWidget(statusBar);
}
