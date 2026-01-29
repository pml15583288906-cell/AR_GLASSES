#ifndef QUEXIANVIEW_HPP
#define QUEXIANVIEW_HPP

#include <gui_generated/quexian_screen/quexianViewBase.hpp>
#include <gui/quexian_screen/quexianPresenter.hpp>

class quexianView : public quexianViewBase
{
public:
    quexianView();
    virtual ~quexianView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // QUEXIANVIEW_HPP
