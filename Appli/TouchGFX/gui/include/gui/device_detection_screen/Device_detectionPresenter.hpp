#ifndef DEVICE_DETECTIONPRESENTER_HPP
#define DEVICE_DETECTIONPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

class Device_detectionView;

class Device_detectionPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    Device_detectionPresenter(Device_detectionView& v);
    virtual void activate();
    virtual void deactivate();
    virtual void handleTickEvent();  // 添加这个方法声明
    virtual ~Device_detectionPresenter() {}

    // 添加获取 Model 的方法（如果 ModelListener 中没有的话）
    Model* getModel() { return model; }

private:
    Device_detectionPresenter();
    Device_detectionView& view;
};

#endif // DEVICE_DETECTIONPRESENTER_HPP
