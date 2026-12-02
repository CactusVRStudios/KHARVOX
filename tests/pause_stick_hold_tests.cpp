#include "../src/openxr/PauseStickHold.h"
#include <iostream>

int main() {
    kharvox::PauseStickHold stick;
    auto sample = [&](int ms, bool pressed, bool menu = false, bool active = true,
                      std::int64_t lastChange = 0) {
        return stick.update(active, pressed, menu, lastChange,
            kharvox::PauseStickHold::Clock::time_point{} + std::chrono::milliseconds(ms));
    };
    auto check = [](bool condition, const char* message) {
        if (!condition) std::cerr << message << '\n';
        return condition;
    };

    if (!check(!sample(0,true) && !sample(650,false) && !sample(700,true) &&
               !sample(1699,true) && sample(1700,true),
               "Short presses must not accumulate, and 1000 ms must qualify")) return 1;
    if (!check(sample(1770,true) && !sample(1800,true,true) && !sample(3100,true,true) &&
               !sample(3120,false,true) && sample(3130,true,true) && !sample(3150,true) &&
               !sample(4300,true) && !sample(4310,false),
               "Holding must not toggle twice; a fresh click must resume immediately")) return 1;
    if (!check(!sample(5000,true) && !sample(6000,true,true) &&
               !sample(6200,true) && !sample(6300,false),
               "Opening the menu elsewhere must cancel a pending hold")) return 1;
    if (!check(!sample(7000,true) && !sample(7950,false,false,false) &&
               !sample(10000,true) && !sample(10500,true,true) && !sample(10600,false),
               "An inactive action is not a physical release")) return 1;
    if (!check(!sample(11000,true) && !sample(11999,true),
               "An interruption must discard the previous elapsed time")) return 1;
    stick.cancel();
    if (!check(!sample(14000,true) && !sample(14020,false) && !sample(14500,true) &&
               sample(15500,true) && !sample(15520,false),
               "Focus loss must require a released stick before the next hold")) return 1;
    if (!check(!sample(16000,true,false,true,10) && !sample(17100,true,false,true,20) &&
               !sample(18099,true,false,true,20) && sample(18100,true,false,true,20),
               "A newer OpenXR press must start its own hold after a missed release")) return 1;
    return 0;
}
