#include <gui/device_detection_screen/Device_detectionView.hpp>

Device_detectionView::Device_detectionView()
    : tickCounter(0), timeInitialized(false)
{
}

void Device_detectionView::setupScreen()
{
    Device_detectionViewBase::setupScreen();
    tickCounter = 0;

    // 设置初始显示文本 - 使用英文
    const touchgfx::Unicode::UnicodeChar initializingText[] =
        {'L', 'o', 'a', 'd', 'i', 'n', 'g', ' ', 't', 'i', 'm', 'e', '.', '.', '.', 0};
    text_time.setWildcard(initializingText);
    text_time.invalidate();

    // 立即尝试获取时间
    updateCurrentTime();
}

void Device_detectionView::updateCurrentTime()
{
    if (presenter)
    {
        Device_detectionPresenter* deviceDetectionPresenter = static_cast<Device_detectionPresenter*>(presenter);
        if (deviceDetectionPresenter)
        {
            Model* model = deviceDetectionPresenter->getModel();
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

void Device_detectionView::tearDownScreen()
{
    Device_detectionViewBase::tearDownScreen();
}

void Device_detectionView::handleTickEvent()
{
    tickCounter++;
    if (tickCounter >= 60)
    {
        tickCounter = 0;
        updateCurrentTime();
    }
}
