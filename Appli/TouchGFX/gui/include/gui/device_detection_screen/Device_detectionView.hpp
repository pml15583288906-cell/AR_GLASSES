#ifndef DEVICE_DETECTIONVIEW_HPP
#define DEVICE_DETECTIONVIEW_HPP

#include <gui_generated/device_detection_screen/Device_detectionViewBase.hpp>
#include <gui/device_detection_screen/Device_detectionPresenter.hpp>
#include <touchgfx/hal/Types.hpp>

class Device_detectionView : public Device_detectionViewBase
{
public:
    Device_detectionView();
    virtual ~Device_detectionView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

private:
    uint16_t tickCounter;
    touchgfx::Unicode::UnicodeChar timeBuffer[50];  // 增大缓冲区
    bool timeInitialized;  // 标记时间是否已初始化

    void updateCurrentTime();  // 添加这个私有方法声明
};

#endif // DEVICE_DETECTIONVIEW_HPP
