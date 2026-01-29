#ifndef SHEBEIPRESENTER_HPP
#define SHEBEIPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class shebeiView;

class shebeiPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    shebeiPresenter(shebeiView& v);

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

    virtual ~shebeiPresenter() {}

private:
    shebeiPresenter();

    shebeiView& view;
};

#endif // SHEBEIPRESENTER_HPP
