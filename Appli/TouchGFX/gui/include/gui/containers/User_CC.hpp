#ifndef USER_CC_HPP
#define USER_CC_HPP

#include <gui_generated/containers/User_CCBase.hpp>

class User_CC : public User_CCBase
{
public:
    User_CC();
    virtual ~User_CC() {}

    virtual void initialize();
protected:
};

#endif // USER_CC_HPP
