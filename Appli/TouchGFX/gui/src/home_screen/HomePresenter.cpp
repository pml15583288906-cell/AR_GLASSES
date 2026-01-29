#include <gui/home_screen/HomeView.hpp>
#include <gui/home_screen/HomePresenter.hpp>

HomePresenter::HomePresenter(HomeView& v)
    : view(v)
{
}

void HomePresenter::activate()
{
    // 界面激活时，立即更新时间
    if (model)
    {
        touchgfx::Unicode::UnicodeChar tempBuffer[20];
        model->getCurrentTimeString(tempBuffer, sizeof(tempBuffer)/sizeof(tempBuffer[0]));
        // HomeView 会自己处理时间更新
    }
}

void HomePresenter::deactivate()
{
}

void HomePresenter::handleTickEvent()
{
    // 在 Presenter 中处理 tick 事件，如果需要的话
    // 现在时间更新由 View 处理，所以这里可以留空
}
