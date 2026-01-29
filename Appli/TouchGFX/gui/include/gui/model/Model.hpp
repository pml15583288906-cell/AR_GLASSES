#ifndef MODEL_HPP
#define MODEL_HPP

#include <touchgfx/hal/Types.hpp>
#include <touchgfx/Unicode.hpp>

class ModelListener;

class Model
{
public:
    Model();
    void bind(ModelListener* listener) { modelListener = listener; }

    void tick();
    // 添加一个公共方法来获取当前时间字符串
    void getCurrentTimeString(touchgfx::Unicode::UnicodeChar* buffer, int bufferSize);

protected:
    ModelListener* modelListener;

private:
    // 移除 uptimeStr，改为直接生成时间
};

#endif // MODEL_HPP
