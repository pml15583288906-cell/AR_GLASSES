#ifndef AI_DIALOGUEPRESENTER_HPP
#define AI_DIALOGUEPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class AI_dialogueView;

class AI_dialoguePresenter : public touchgfx::Presenter, public ModelListener
{
public:
    AI_dialoguePresenter(AI_dialogueView& v);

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

    virtual ~AI_dialoguePresenter() {}

private:
    AI_dialoguePresenter();

    AI_dialogueView& view;
};

#endif // AI_DIALOGUEPRESENTER_HPP
