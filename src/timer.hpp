#pragma once

#include <chrono>
#include <string>

// Counts up to a fixed session length. Can be paused and resumed.
class Timer {
    public:
        enum class State { Idle, Running, Paused };

        explicit Timer(std::chrono::seconds length): length(length) {}

        // Starts, pauses, or resumes, depending on the current state.
        void toggle();

        // Back to idle, discarding any progress.
        void reset();

        // Returns true once when the session completes, then goes back to idle.
        bool update();

        // Only takes effect while idle.
        void setLength(std::chrono::seconds length) {
            if (state == State::Idle) this->length = length;
        }

        State getState() const { return state; }
        std::chrono::seconds getLength() const { return length; }
        std::chrono::seconds elapsed() const;
        std::chrono::seconds remaining() const { return length - elapsed(); }

        // From 0 to 1.
        float progress() const {
            return static_cast<float>(elapsed().count()) / length.count();
        }

    private:
        using Clock = std::chrono::steady_clock;

        std::chrono::seconds length;
        State state = State::Idle;
        Clock::time_point startedAt;
        Clock::duration accumulated{0}; // time from before the last pause
};

// Formats as MM:SS.
std::string formatTime(std::chrono::seconds time);
