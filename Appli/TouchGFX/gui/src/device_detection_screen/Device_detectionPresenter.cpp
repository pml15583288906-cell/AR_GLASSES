#include <gui/device_detection_screen/Device_detectionView.hpp>
#include <gui/device_detection_screen/Device_detectionPresenter.hpp>

Device_detectionPresenter::Device_detectionPresenter(Device_detectionView& v)
    : view(v)
{
}

void Device_detectionPresenter::activate()
{
    // 界面激活时，立即更新时间
    if (model)
    {
        touchgfx::Unicode::UnicodeChar tempBuffer[20];
        model->getCurrentTimeString(tempBuffer, sizeof(tempBuffer)/sizeof(tempBuffer[0]));
        // Device_detectionView 会自己处理时间更新
    }
}

void Device_detectionPresenter::deactivate()
{
}

void Device_detectionPresenter::handleTickEvent()
{
    // 在 Presenter 中处理 tick 事件，如果需要的话
    // 现在时间更新由 View 处理，所以这里可以留空
}
