#ifndef MOON_INCLUDE_MOON_SINGLETON_H
#define MOON_INCLUDE_MOON_SINGLETON_H

#include <moon/macros.h>

template<typename T>
class Singleton {
public:
    static T& Instance() {
        static T instance;
        return instance;
    }
private:
    DISALLOW_COPY_AND_MOVE(Singleton);
protected:
    Singleton() = default;
    ~Singleton() = default;
};

#endif