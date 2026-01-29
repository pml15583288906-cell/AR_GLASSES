#ifndef QUEXIANPRESENTER_HPP
#define QUEXIANPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class quexianView;

class quexianPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    quexianPresenter(quexianView& v);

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

    virtual ~quexianPresenter() {}

private:
    quexianPresenter();

    quexianView& view;
};

#endif // QUEXIANPRESENTER_HPP
