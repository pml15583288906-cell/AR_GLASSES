#ifndef SHEBEIVIEW_HPP
#define SHEBEIVIEW_HPP

#include <gui_generated/shebei_screen/shebeiViewBase.hpp>
#include <gui/shebei_screen/shebeiPresenter.hpp>

class shebeiView : public shebeiViewBase
{
public:
    shebeiView();
    virtual ~shebeiView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();
protected:
};

#endif // SHEBEIVIEW_HPP
