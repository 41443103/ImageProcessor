#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QAction>
#include <QFileDialog>
#include <QIcon>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QPixmap>
#include <QScrollArea>
#include <QSlider>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>
#include <QToolButton>
#include <QTransform>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    resize(960, 640);
    setWindowTitle(tr("桌面影像處理工具 - Week 10 基礎版"));

    setupCentralWidget();
    setupActions();
    setupMenus();
    setupToolBar();

    ui->statusbar->showMessage(tr("就緒"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupCentralWidget()
{
    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setAlignment(Qt::AlignCenter);

    m_imageLabel = new QLabel(scrollArea);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setText(tr("影像工作區（請由 File -> Open 開啟圖片）"));

    scrollArea->setWidget(m_imageLabel);
    setCentralWidget(scrollArea);
}

void MainWindow::setupActions()
{
    m_openAction = new QAction(tr("&Open..."), this);
    m_openAction->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    m_openAction->setShortcut(QKeySequence::Open);
    m_openAction->setStatusTip(tr("開啟影像檔案"));
    connect(m_openAction, &QAction::triggered, this, &MainWindow::onOpenImage);

    m_saveAction = new QAction(tr("&Save..."), this);
    m_saveAction->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    m_saveAction->setShortcut(QKeySequence::Save);
    m_saveAction->setStatusTip(tr("儲存目前影像"));
    connect(m_saveAction, &QAction::triggered, this, &MainWindow::onSaveImage);

    m_exitAction = new QAction(tr("E&xit"), this);
    m_exitAction->setIcon(style()->standardIcon(QStyle::SP_DialogCloseButton));
    m_exitAction->setShortcut(QKeySequence::Quit);
    m_exitAction->setStatusTip(tr("離開程式"));
    connect(m_exitAction, &QAction::triggered, this, &QWidget::close);

    m_placeholderEditAction = new QAction(tr("Edit Placeholder"), this);
    m_placeholderEditAction->setStatusTip(tr("後續影像處理功能擴充點"));
    m_placeholderEditAction->setEnabled(false);

    m_rotateCcwAction = new QAction(tr("逆時針旋轉 90°(&L)"), this);
    m_rotateCcwAction->setStatusTip(tr("將目前影像逆時針旋轉 90 度並連動拉桿"));
    connect(m_rotateCcwAction, &QAction::triggered, this, &MainWindow::onRotateCounterClockwise90);

    m_rotateCwAction = new QAction(tr("順時針旋轉 90°(&R)"), this);
    m_rotateCwAction->setStatusTip(tr("將目前影像順時針旋轉 90 度並連動拉桿"));
    connect(m_rotateCwAction, &QAction::triggered, this, &MainWindow::onRotateClockwise90);

    m_mirrorHorizontalAction = new QAction(tr("水平鏡射(&H)"), this);
    m_mirrorHorizontalAction->setStatusTip(tr("將目前影像做水平鏡射翻轉"));
    connect(m_mirrorHorizontalAction, &QAction::triggered, this, &MainWindow::onMirrorHorizontal);

    m_mirrorVerticalAction = new QAction(tr("垂直鏡射(&V)"), this);
    m_mirrorVerticalAction->setStatusTip(tr("將目前影像做垂直鏡射翻轉"));
    connect(m_mirrorVerticalAction, &QAction::triggered, this, &MainWindow::onMirrorVertical);

    m_rotateMenu = new QMenu(this);
    m_rotateMenu->addAction(m_rotateCcwAction);
    m_rotateMenu->addAction(m_rotateCwAction);
    m_rotateMenu->addSeparator();
    m_rotateMenu->addAction(m_mirrorHorizontalAction);
    m_rotateMenu->addAction(m_mirrorVerticalAction);

    m_rotateMenuAction = new QAction(tr("轉向(&T)"), this);
    m_rotateMenuAction->setStatusTip(tr("選擇順時針、逆時針旋轉或水平／垂直鏡射"));
    m_rotateMenuAction->setMenu(m_rotateMenu);

    m_resetAngleAction = new QAction(tr("重設角度(&0)"), this);
    m_resetAngleAction->setStatusTip(tr("將角度歸零並還原至原始影像"));
    connect(m_resetAngleAction, &QAction::triggered, this, &MainWindow::onResetAngleSlider);

    updateActionStates();
}

void MainWindow::setupMenus()
{
    m_fileMenu = ui->menubar->addMenu(tr("&File"));
    m_fileMenu->addAction(m_openAction);
    m_fileMenu->addAction(m_saveAction);
    m_fileMenu->addSeparator();
    m_fileMenu->addAction(m_exitAction);

    m_imageMenu = ui->menubar->addMenu(tr("&Image"));
    m_imageMenu->addAction(m_rotateCcwAction);
    m_imageMenu->addAction(m_rotateCwAction);
    m_imageMenu->addSeparator();
    m_imageMenu->addAction(m_mirrorHorizontalAction);
    m_imageMenu->addAction(m_mirrorVerticalAction);
    m_imageMenu->addSeparator();
    m_imageMenu->addAction(m_resetAngleAction);
    m_imageMenu->addSeparator();
    m_imageMenu->addAction(m_placeholderEditAction);

    m_editMenu = ui->menubar->addMenu(tr("&Edit"));
    m_editMenu->addAction(m_placeholderEditAction);
}

void MainWindow::setupToolBar()
{
    m_mainToolBar = addToolBar(tr("Main ToolBar"));
    m_mainToolBar->setObjectName("MainToolBar");
    m_mainToolBar->addAction(m_openAction);
    m_mainToolBar->addAction(m_saveAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_rotateMenuAction);
    if (auto *rotateBtn = qobject_cast<QToolButton *>(m_mainToolBar->widgetForAction(m_rotateMenuAction))) {
        rotateBtn->setPopupMode(QToolButton::InstantPopup);
    }

    m_mainToolBar->addSeparator();
    m_mainToolBar->addWidget(new QLabel(tr(" 角度："), this));

    m_angleSlider = new QSlider(Qt::Horizontal, this);
    m_angleSlider->setRange(-180, 180);
    m_angleSlider->setValue(0);
    m_angleSlider->setFixedWidth(140);
    m_angleSlider->setToolTip(tr("拖曳調整角度（-180° ～ +180°），放開後停在該角度"));
    connect(m_angleSlider, &QSlider::valueChanged, this, &MainWindow::onAngleSliderChanged);
    m_mainToolBar->addWidget(m_angleSlider);

    m_angleValueLabel = new QLabel(tr(" 0° "), this);
    m_angleValueLabel->setMinimumWidth(42);
    m_mainToolBar->addWidget(m_angleValueLabel);

    m_mainToolBar->addAction(m_resetAngleAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_exitAction);

    updateActionStates();
}

void MainWindow::onOpenImage()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("開啟影像"),
        QString(),
        tr("Images (*.png *.jpg *.jpeg *.bmp);;All Files (*)")
        );

    // R6：取消選檔時安全返回，維持原畫面與狀態
    if (filePath.isEmpty()) {
        return;
    }

    QImage loaded(filePath);
    if (loaded.isNull()) {
        QMessageBox::warning(this, tr("開啟失敗"), tr("無法讀取所選的影像檔案。"));
        return;
    }

    // R4：保留原始影像備份，m_baseImage 作為目前角度旋轉基準
    m_originalImage = loaded;
    m_baseImage = loaded;
    m_currentImage = loaded;
    m_currentAngle = 0;

    if (m_angleSlider) {
        m_angleSlider->blockSignals(true);
        m_angleSlider->setValue(0);
        m_angleSlider->blockSignals(false);
    }
    if (m_angleValueLabel) {
        m_angleValueLabel->setText(tr(" 0° "));
    }

    updateActionStates();
    updateImageView();
    ui->statusbar->showMessage(tr("已載入：%1（%2x%3）")
                                   .arg(filePath)
                                   .arg(m_currentImage.width())
                                   .arg(m_currentImage.height()));
}

void MainWindow::onSaveImage()
{
    if (m_currentImage.isNull()) {
        return;
    }

    const QString filePath = QFileDialog::getSaveFileName(
        this,
        tr("儲存影像"),
        QString("output.png"),
        tr("PNG Image (*.png);;JPEG Image (*.jpg *.jpeg);;BMP Image (*.bmp)")
        );

    if (filePath.isEmpty()) {
        return;
    }

    if (!m_currentImage.save(filePath)) {
        QMessageBox::warning(this, tr("儲存失敗"), tr("無法將影像儲存至指定路徑。"));
        return;
    }

    ui->statusbar->showMessage(tr("已儲存：%1").arg(filePath));
}

void MainWindow::updateImageView()
{
    if (m_currentImage.isNull() || !m_imageLabel) {
        return;
    }

    m_imageLabel->setPixmap(QPixmap::fromImage(m_currentImage));
    m_imageLabel->resize(m_currentImage.size());
}

int MainWindow::normalizeAngle(int angleDegrees) const
{
    int deg = angleDegrees;
    while (deg > 180) {
        deg -= 360;
    }
    while (deg < -180) {
        deg += 360;
    }
    return deg;
}

void MainWindow::setAngleState(int angleDegrees, const QString &statusPrefix)
{
    if (m_baseImage.isNull()) {
        updateActionStates();
        return;
    }

    m_currentAngle = normalizeAngle(angleDegrees);

    if (m_angleSlider) {
        m_angleSlider->blockSignals(true);
        m_angleSlider->setValue(m_currentAngle);
        m_angleSlider->blockSignals(false);
    }
    if (m_angleValueLabel) {
        m_angleValueLabel->setText(tr(" %1° ").arg(m_currentAngle));
    }

    QTransform transform;
    transform.rotate(static_cast<qreal>(m_currentAngle));
    m_currentImage = m_baseImage.transformed(transform, Qt::SmoothTransformation);

    updateImageView();
    ui->statusbar->showMessage(tr("%1（目前角度：%2°，尺寸：%3x%4，原圖已保留）")
                                   .arg(statusPrefix)
                                   .arg(m_currentAngle)
                                   .arg(m_currentImage.width())
                                   .arg(m_currentImage.height()));
}

void MainWindow::mirrorCurrentImage(bool horizontal, bool vertical)
{
    if (m_currentImage.isNull()) {
        updateActionStates();
        return;
    }

    m_currentImage = m_currentImage.mirrored(horizontal, vertical);
    m_baseImage = m_currentImage;
    m_currentAngle = 0;

    if (m_angleSlider) {
        m_angleSlider->blockSignals(true);
        m_angleSlider->setValue(0);
        m_angleSlider->blockSignals(false);
    }
    if (m_angleValueLabel) {
        m_angleValueLabel->setText(tr(" 0° "));
    }

    updateImageView();
    const QString modeText = (horizontal && vertical) ? tr("水平＋垂直鏡射")
                             : horizontal              ? tr("水平鏡射")
                                                      : tr("垂直鏡射");
    ui->statusbar->showMessage(tr("已執行%1（目前尺寸：%2x%3，原圖已保留）")
                                   .arg(modeText)
                                   .arg(m_currentImage.width())
                                   .arg(m_currentImage.height()));
}

void MainWindow::onRotateClockwise90()
{
    setAngleState(m_currentAngle + 90, tr("已順時針旋轉 90°"));
}

void MainWindow::onRotateCounterClockwise90()
{
    setAngleState(m_currentAngle - 90, tr("已逆時針旋轉 90°"));
}

void MainWindow::onMirrorHorizontal()
{
    mirrorCurrentImage(true, false);
}

void MainWindow::onMirrorVertical()
{
    mirrorCurrentImage(false, true);
}

void MainWindow::onAngleSliderChanged(int value)
{
    setAngleState(value, tr("調整角度"));
}

void MainWindow::onResetAngleSlider()
{
    if (m_originalImage.isNull()) {
        updateActionStates();
        return;
    }

    m_baseImage = m_originalImage;
    setAngleState(0, tr("已重設角度"));
}

void MainWindow::updateActionStates()
{
    const bool hasImage = !m_currentImage.isNull();
    if (m_saveAction) {
        m_saveAction->setEnabled(hasImage);
    }
    if (m_rotateMenuAction) {
        m_rotateMenuAction->setEnabled(hasImage);
    }
    if (m_rotateCwAction) {
        m_rotateCwAction->setEnabled(hasImage);
    }
    if (m_rotateCcwAction) {
        m_rotateCcwAction->setEnabled(hasImage);
    }
    if (m_mirrorHorizontalAction) {
        m_mirrorHorizontalAction->setEnabled(hasImage);
    }
    if (m_mirrorVerticalAction) {
        m_mirrorVerticalAction->setEnabled(hasImage);
    }
    if (m_angleSlider) {
        m_angleSlider->setEnabled(hasImage);
    }
    if (m_resetAngleAction) {
        m_resetAngleAction->setEnabled(hasImage);
    }
}