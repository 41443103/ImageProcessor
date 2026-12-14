#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QAction;
class QLabel;
class QMenu;
class QSlider;
class QToolBar;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpenImage();
    void onSaveImage();
    void onRotateClockwise90();
    void onRotateCounterClockwise90();
    void onMirrorHorizontal();
    void onMirrorVertical();
    void onAngleSliderChanged(int value);
    void onResetAngleSlider();

private:
    void setupCentralWidget();
    void setupActions();
    void setupMenus();
    void setupToolBar();
    void updateImageView();
    int normalizeAngle(int angleDegrees) const;
    void setAngleState(int angleDegrees, const QString &statusPrefix);
    void mirrorCurrentImage(bool horizontal, bool vertical);
    void updateActionStates();

    Ui::MainWindow *ui;

    // 未來影像工作區的基礎
    QLabel *m_imageLabel = nullptr;
    QImage m_currentImage;

    // 核心 QAction（Open / Save / Exit 與預留編輯動作）
    QAction *m_openAction = nullptr;
    QAction *m_saveAction = nullptr;
    QAction *m_exitAction = nullptr;
    QAction *m_placeholderEditAction = nullptr;

    // 選單與工具列
    QMenu *m_fileMenu = nullptr;
    QMenu *m_imageMenu = nullptr;
    QMenu *m_editMenu = nullptr;
    QToolBar *m_mainToolBar = nullptr;

    // 本週擴充成員（原圖保留、轉向選單、鏡射與任意角度拉桿）
    QImage m_originalImage;
    QImage m_baseImage;
    int m_currentAngle = 0;
    QAction *m_rotateMenuAction = nullptr;
    QMenu *m_rotateMenu = nullptr;
    QAction *m_rotateCwAction = nullptr;
    QAction *m_rotateCcwAction = nullptr;
    QAction *m_mirrorHorizontalAction = nullptr;
    QAction *m_mirrorVerticalAction = nullptr;
    QSlider *m_angleSlider = nullptr;
    QLabel *m_angleValueLabel = nullptr;
    QAction *m_resetAngleAction = nullptr;
};

#endif // MAINWINDOW_H