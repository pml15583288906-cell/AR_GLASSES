#ifndef CAMERAVIEW_HPP
#define CAMERAVIEW_HPP

#include <gui_generated/camera_screen/CameraViewBase.hpp>
#include <gui/camera_screen/CameraPresenter.hpp>
#include <touchgfx/hal/Types.hpp>

class CameraView : public CameraViewBase
{
public:
    CameraView();
    virtual ~CameraView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

private:
    uint16_t tickCounter;
    touchgfx::Unicode::UnicodeChar timeBuffer[50];  // 增大缓冲区
    bool timeInitialized;  // 标记时间是否已初始化

    void updateCurrentTime();  // 添加这个私有方法声明
};

#endif // CAMERAVIEW_HPP
