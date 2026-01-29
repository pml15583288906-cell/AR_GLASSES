#ifndef MENUPRESENTER_HPP
#define MENUPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

class MenuView;

class MenuPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    MenuPresenter(MenuView& v);
    virtual void activate();
    virtual void deactivate();
    virtual void handleTickEvent();  // 添加这个方法声明
    virtual ~MenuPresenter() {}

    // 添加获取 Model 的方法（如果 ModelListener 中没有的话）
    Model* getModel() { return model; }

private:
    MenuPresenter();
    MenuView& view;
};

#endif // MENUPRESENTER_HPP
