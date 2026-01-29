#ifndef CUEWORDPRESENTER_HPP
#define CUEWORDPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class CuewordView;

class CuewordPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    CuewordPresenter(CuewordView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~CuewordPresenter() {}

private:
    CuewordPresenter();

    CuewordView& view;
};

#endif // CUEWORDPRESENTER_HPP
