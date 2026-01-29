#include <gui/model/Model.hpp>
#include <cstdio>
#include <ctime>
#include <cstdint>
#include <cstring>

Model::Model() : modelListener(nullptr)
{
}

void Model::tick()
{
    // 留空
}

void Model::getCurrentTimeString(touchgfx::Unicode::UnicodeChar* buffer, int bufferSize)
{
    if (buffer == nullptr || bufferSize <= 0)
    {
        return; // 安全检查
    }

    // 获取当前系统时间
    std::time_t now = std::time(0);
    std::tm* localTime = std::localtime(&now);

    // 格式化时间为 HH:MM:SS
    char tempStr[20];
    int result = std::strftime(tempStr, sizeof(tempStr), "%H:%M:%S", localTime);

    if (result > 0 && result < (int)sizeof(tempStr))
    {
        // 将 char 字符串转换为 UnicodeChar - 添加安全边界检查
        int i;
        for (i = 0; i < bufferSize - 1 && tempStr[i] != '\0'; i++)
        {
            buffer[i] = static_cast<touchgfx::Unicode::UnicodeChar>(tempStr[i]);
        }
        buffer[i] = 0; // 确保字符串结束
    }
    else
    {
        // 如果获取时间失败，设置默认时间
        const char* defaultTime = "00:00:00";
        for (int i = 0; i < bufferSize - 1 && defaultTime[i] != '\0'; i++)
        {
            buffer[i] = static_cast<touchgfx::Unicode::UnicodeChar>(defaultTime[i]);
        }
        buffer[8] = 0;
    }
}
