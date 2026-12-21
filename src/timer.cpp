#include "timer.hpp"

#include <algorithm>
#include <cstdio>

void Timer::toggle() {
    if (state == State::Running) {
        accumulated += Clock::now() - startedAt;
        state = State::Paused;
    } else {
        startedAt = Clock::now();
        state = State::Running;
    }
}

void Timer::reset() {
    accumulated = Clock::duration::zero();
    state = State::Idle;
}

bool Timer::update() {
    if (state != State::Running || elapsed() < length) return false;

    reset();
    return true;
}

std::chrono::seconds Timer::elapsed() const {
    auto total = accumulated;
    if (state == State::Running) total += Clock::now() - startedAt;

    return std::min(std::chrono::duration_cast<std::chrono::seconds>(total), length);
}

std::string formatTime(std::chrono::seconds time) {
    char text[32];
    long long total = time.count();
    std::snprintf(text, sizeof text, "%02lld:%02lld", total / 60, total % 60);
    return text;
}
