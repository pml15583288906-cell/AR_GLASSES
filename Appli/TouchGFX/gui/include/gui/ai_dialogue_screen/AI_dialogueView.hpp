#ifndef AI_DIALOGUEVIEW_HPP
#define AI_DIALOGUEVIEW_HPP

#include <gui_generated/ai_dialogue_screen/AI_dialogueViewBase.hpp>
#include <gui/ai_dialogue_screen/AI_dialoguePresenter.hpp>

class AI_dialogueView : public AI_dialogueViewBase
{
public:
    AI_dialogueView();
    virtual ~AI_dialogueView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // AI_DIALOGUEVIEW_HPP
