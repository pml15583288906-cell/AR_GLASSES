#ifndef CUEWORDVIEW_HPP
#define CUEWORDVIEW_HPP

#include <gui_generated/cueword_screen/CuewordViewBase.hpp>
#include <gui/cueword_screen/CuewordPresenter.hpp>

class CuewordView : public CuewordViewBase
{
public:
    CuewordView();
    virtual ~CuewordView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // CUEWORDVIEW_HPP
