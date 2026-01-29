#ifndef HONGWAIPRESENTER_HPP
#define HONGWAIPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class hongwaiView;

class hongwaiPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    hongwaiPresenter(hongwaiView& v);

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

    virtual ~hongwaiPresenter() {}

private:
    hongwaiPresenter();

    hongwaiView& view;
};

#endif // HONGWAIPRESENTER_HPP
