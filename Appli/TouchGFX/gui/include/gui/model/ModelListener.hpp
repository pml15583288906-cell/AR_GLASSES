#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <touchgfx/Unicode.hpp>

class Model; // 前向声明

class ModelListener
{
public:
    ModelListener() : model(nullptr) {}
    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    // 添加一个公共方法来获取 Model
    Model* getModel() { return model; }

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
