#include "Timer.h"

Timer::Timer() {
    time = 0;
}

void Timer::Update(float dt) {
    time += dt;
}

void Timer::restart() {
    time = 0;
}

float Timer::Get() {
    return time;
}