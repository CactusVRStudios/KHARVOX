#pragma once
#include <chrono>
#include <cstdint>

namespace kharvox {
class PauseStickHold {
public:
    using Clock = std::chrono::steady_clock;

    void cancel() { waitForRelease = true; }

    bool update(bool active, bool pressed, bool menuOpen, std::int64_t lastChangeTime,
                Clock::time_point now) {
        if (!active) {
            cancel();
            return false;
        }
        if (!pressed) {
            held = false;
            waitForRelease = false;
            return false;
        }
        if (waitForRelease) return false;

        // A newer OpenXR press can reveal a release between two input polls.
        if (!held || (lastChangeTime && pressTime && lastChangeTime != pressTime)) {
            held = true;
            startedInMenu = menuOpen;
            started = now;
        }
        pressTime = lastChangeTime;
        if (menuOpen != startedInMenu) {
            cancel();
            return false;
        }
        return startedInMenu || now - started >= std::chrono::seconds(1);
    }

private:
    bool held{}, startedInMenu{}, waitForRelease{};
    std::int64_t pressTime{};
    Clock::time_point started{};
};
}
