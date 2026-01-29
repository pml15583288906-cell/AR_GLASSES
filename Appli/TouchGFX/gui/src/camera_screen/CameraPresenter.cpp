#include <gui/camera_screen/CameraView.hpp>
#include <gui/camera_screen/CameraPresenter.hpp>

CameraPresenter::CameraPresenter(CameraView& v)
    : view(v)
{
}

void CameraPresenter::activate()
{
    // 界面激活时，立即更新时间
    if (model)
    {
        touchgfx::Unicode::UnicodeChar tempBuffer[20];
        model->getCurrentTimeString(tempBuffer, sizeof(tempBuffer)/sizeof(tempBuffer[0]));
        // CameraView 会自己处理时间更新
    }
}

void CameraPresenter::deactivate()
{
}

void CameraPresenter::handleTickEvent()
{
    // 在 Presenter 中处理 tick 事件，如果需要的话
    // 现在时间更新由 View 处理，所以这里可以留空
}
