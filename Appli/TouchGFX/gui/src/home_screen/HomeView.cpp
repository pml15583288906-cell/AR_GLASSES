#include <gui/home_screen/HomeView.hpp>

HomeView::HomeView()
    : tickCounter(0), timeInitialized(false)
{
}

void HomeView::setupScreen()
{
    HomeViewBase::setupScreen();
    tickCounter = 0;

    // 设置初始显示文本 - 使用英文
    const touchgfx::Unicode::UnicodeChar initializingText[] =
        {'L', 'o', 'a', 'd', 'i', 'n', 'g', ' ', 't', 'i', 'm', 'e', '.', '.', '.', 0};
    text_time.setWildcard(initializingText);
    text_time.invalidate();

    // 立即尝试获取时间
    updateCurrentTime();
}

void HomeView::updateCurrentTime()
{
    if (presenter)
    {
        HomePresenter* homePresenter = static_cast<HomePresenter*>(presenter);
        if (homePresenter)
        {
            Model* model = homePresenter->getModel();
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

void HomeView::tearDownScreen()
{
    HomeViewBase::tearDownScreen();
}

void HomeView::handleTickEvent()
{
    tickCounter++;
    if (tickCounter >= 60)
    {
        tickCounter = 0;
        updateCurrentTime();
    }
}
