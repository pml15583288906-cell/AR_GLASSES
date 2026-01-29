#ifndef CAMERAPRESENTER_HPP
#define CAMERAPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

class CameraView;

class CameraPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    CameraPresenter(CameraView& v);
    virtual void activate();
    virtual void deactivate();
    virtual void handleTickEvent();  // 添加这个方法声明
    virtual ~CameraPresenter() {}

    // 添加获取 Model 的方法（如果 ModelListener 中没有的话）
    Model* getModel() { return model; }

private:
    CameraPresenter();
    CameraView& view;
};

#endif // CAMERAPRESENTER_HPP
