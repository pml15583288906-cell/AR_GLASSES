#ifndef MENUVIEW_HPP
#define MENUVIEW_HPP

#include <gui_generated/menu_screen/MenuViewBase.hpp>
#include <gui/menu_screen/MenuPresenter.hpp>
#include <touchgfx/hal/Types.hpp>

class MenuView : public MenuViewBase
{
public:
    MenuView();
    virtual ~MenuView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

private:
    uint16_t tickCounter;
    touchgfx::Unicode::UnicodeChar timeBuffer[50];  // 增大缓冲区
    bool timeInitialized;  // 标记时间是否已初始化

    void updateCurrentTime();  // 添加这个私有方法声明
};

#endif // MENUVIEW_HPP
