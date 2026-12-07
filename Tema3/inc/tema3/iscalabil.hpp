#pragma once

namespace geometrie {

// a doua interfata
class IScalabil {
public:
    virtual void scaleaza(double factor) = 0;
    virtual ~IScalabil() {}
};

}
