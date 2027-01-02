#pragma once
#include <concepts>

namespace srn{
    template<typename T>
    class animator{
        T start;
        T end;
        double duration;

        public:
            animator(const T& startI, const T& endI, double durationI);
            double getDuration() const;
            T getState(double elapse) const;

    };
}