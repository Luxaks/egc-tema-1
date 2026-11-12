#pragma once

#include "tema1/utils.h"

#include <cstdlib>
#include <ctime>

namespace m1 {
    class Dice {
    public:
        inline static void Init() {
            srand(time(nullptr));
        }
    
        inline static value::Element Roll() {
            return static_cast<value::Element>(rand() % value::Element::NONE);
        }
    };
}