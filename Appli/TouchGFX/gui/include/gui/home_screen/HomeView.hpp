#ifndef HOMEVIEW_HPP
#define HOMEVIEW_HPP

#include <gui_generated/home_screen/HomeViewBase.hpp>
#include <gui/home_screen/HomePresenter.hpp>
#include <touchgfx/hal/Types.hpp>

class HomeView : public HomeViewBase
{
public:
    HomeView();
    virtual ~HomeView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

private:
    uint16_t tickCounter;
    touchgfx::Unicode::UnicodeChar timeBuffer[50];  // 增大缓冲区
    bool timeInitialized;  // 标记时间是否已初始化

    void updateCurrentTime();  // 添加这个私有方法声明
};

#endif // HOMEVIEW_HPP
