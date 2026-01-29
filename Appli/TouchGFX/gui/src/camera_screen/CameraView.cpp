#include <gui/camera_screen/CameraView.hpp>

CameraView::CameraView()
    : tickCounter(0), timeInitialized(false)
{
}

void CameraView::setupScreen()
{
    CameraViewBase::setupScreen();
    tickCounter = 0;

    // 设置初始显示文本 - 使用英文
    const touchgfx::Unicode::UnicodeChar initializingText[] =
        {'L', 'o', 'a', 'd', 'i', 'n', 'g', ' ', 't', 'i', 'm', 'e', '.', '.', '.', 0};
    text_time.setWildcard(initializingText);
    text_time.invalidate();

    // 立即尝试获取时间
    updateCurrentTime();
}

void CameraView::updateCurrentTime()
{
    if (presenter)
    {
        CameraPresenter* cameraPresenter = static_cast<CameraPresenter*>(presenter);
        if (cameraPresenter)
        {
            Model* model = cameraPresenter->getModel();
            if (model)
            {
                model->getCurrentTimeString(timeBuffer, sizeof(timeBuffer)/sizeof(timeBuffer[0]));
                text_time.setWildcard(timeBuffer);
                text_time.invalidate();
                timeInitialized = true;  // 标记已初始化
            }
        }
    }
}

void CameraView::tearDownScreen()
{
    CameraViewBase::tearDownScreen();
}

void CameraView::handleTickEvent()
{
    tickCounter++;
    if (tickCounter >= 60)
    {
        tickCounter = 0;
        updateCurrentTime();
    }
}
