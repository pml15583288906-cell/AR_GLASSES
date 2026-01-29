#ifndef HOMEPRESENTER_HPP
#define HOMEPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

class HomeView;

class HomePresenter : public touchgfx::Presenter, public ModelListener
{
public:
    HomePresenter(HomeView& v);
    virtual void activate();
    virtual void deactivate();
    virtual void handleTickEvent();  // 添加这个方法声明
    virtual ~HomePresenter() {}

    // 添加获取 Model 的方法（如果 ModelListener 中没有的话）
    Model* getModel() { return model; }

private:
    HomePresenter();
    HomeView& view;
};

#endif // HOMEPRESENTER_HPP
