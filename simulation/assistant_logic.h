#ifndef ASSISTANT_LOGIC_H
#define ASSISTANT_LOGIC_H

#include <array>
#include <string>

namespace assistant {

enum class State { Off, Idle, Listening, Responding };

class Model {
public:
    State state() const { return state_; }
    const std::string& display() const { return display_; }
    bool led(unsigned channel) const {
        return channel >= 1 && channel <= leds_.size() && leds_[channel - 1];
    }

    void power(bool enabled) {
        leds_.fill(false);
        state_ = enabled ? State::Idle : State::Off;
        display_ = enabled ? "Sleeping" : "System OFF";
    }

    bool command(const std::string& input) {
        if (state_ == State::Off) return false;
        if (input == "hey assistant" && state_ == State::Idle) {
            state_ = State::Listening;
            display_ = "Listening";
            return true;
        }
        if (state_ != State::Listening) return false;
        if (input == "hello") return respond("Hello!");
        for (unsigned i = 1; i <= leds_.size(); ++i) {
            const std::string name = "LED" + std::to_string(i);
            if (input == "turn on " + name) {
                leds_[i - 1] = true;
                return respond(name + " ON");
            }
        }
        return false;
    }

    void response_finished() {
        if (state_ == State::Responding) {
            state_ = State::Listening;
            display_ = "Listening";
        }
    }

private:
    bool respond(const std::string& message) {
        state_ = State::Responding;
        display_ = message;
        return true;
    }

    State state_ = State::Off;
    std::array<bool, 3> leds_{{false, false, false}};
    std::string display_ = "System OFF";
};

}  // namespace assistant
#endif
