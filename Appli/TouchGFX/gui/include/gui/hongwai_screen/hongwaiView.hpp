#ifndef HONGWAIVIEW_HPP
#define HONGWAIVIEW_HPP

#include <gui_generated/hongwai_screen/hongwaiViewBase.hpp>
#include <gui/hongwai_screen/hongwaiPresenter.hpp>

class hongwaiView : public hongwaiViewBase
{
public:
    hongwaiView();
    virtual ~hongwaiView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // HONGWAIVIEW_HPP
