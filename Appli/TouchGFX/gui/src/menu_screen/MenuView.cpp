#include <gui/menu_screen/MenuView.hpp>

MenuView::MenuView()
    : tickCounter(0), timeInitialized(false)
{
}

void MenuView::setupScreen()
{
    MenuViewBase::setupScreen();
    tickCounter = 0;

    // 设置初始显示文本 - 使用英文
    const touchgfx::Unicode::UnicodeChar initializingText[] =
        {'L', 'o', 'a', 'd', 'i', 'n', 'g', ' ', 't', 'i', 'm', 'e', '.', '.', '.', 0};
    text_time.setWildcard(initializingText);
    text_time.invalidate();

    // 立即尝试获取时间
    updateCurrentTime();
}

void MenuView::updateCurrentTime()
{
    if (presenter)
    {
        MenuPresenter* menuPresenter = static_cast<MenuPresenter*>(presenter);
        if (menuPresenter)
        {
            Model* model = menuPresenter->getModel();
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

void MenuView::tearDownScreen()
{
    MenuViewBase::tearDownScreen();
}

void MenuView::handleTickEvent()
{
    tickCounter++;
    if (tickCounter >= 60)
    {
        tickCounter = 0;
        updateCurrentTime();
    }
}
