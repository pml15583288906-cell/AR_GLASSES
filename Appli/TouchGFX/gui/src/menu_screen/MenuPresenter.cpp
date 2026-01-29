#include <gui/menu_screen/MenuView.hpp>
#include <gui/menu_screen/MenuPresenter.hpp>

MenuPresenter::MenuPresenter(MenuView& v)
    : view(v)
{
}

void MenuPresenter::activate()
{
    // 界面激活时，立即更新时间
    if (model)
    {
        touchgfx::Unicode::UnicodeChar tempBuffer[20];
        model->getCurrentTimeString(tempBuffer, sizeof(tempBuffer)/sizeof(tempBuffer[0]));
        // MenuView 会自己处理时间更新
    }
}

void MenuPresenter::deactivate()
{
}

void MenuPresenter::handleTickEvent()
{
    // 在 Presenter 中处理 tick 事件，如果需要的话
    // 现在时间更新由 View 处理，所以这里可以留空
}
