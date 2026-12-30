#include "../simulation/assistant_logic.h"
#include <cassert>
#include <iostream>

using assistant::Model;
using assistant::State;

int main() {
    Model model;
    assert(model.state() == State::Off);
    assert(!model.command("hey assistant"));
    model.power(true);
    assert(model.state() == State::Idle && model.display() == "Sleeping");
    std::cout << "PASS power gating and reset\n";

    assert(!model.command("hello"));
    assert(model.command("hey assistant"));
    assert(model.state() == State::Listening && model.display() == "Listening");
    std::cout << "PASS wake/listening\n";

    assert(model.command("hello"));
    assert(model.state() == State::Responding && model.display() == "Hello!");
    assert(!model.command("turn on LED1"));
    std::cout << "PASS greeting\n";

    model.response_finished();
    assert(!model.command("unrecognised"));
    assert(!model.led(0) && !model.led(4));
    for (unsigned i = 1; i <= 3; ++i) {
        assert(model.command("turn on LED" + std::to_string(i)));
        assert(model.led(i));
        model.response_finished();
    }
    std::cout << "PASS LED command handling and invalid input\n";

    assert(model.state() == State::Listening);
    model.power(false);
    assert(model.state() == State::Off && !model.led(1) && !model.led(2) && !model.led(3));
    model.response_finished();
    assert(model.state() == State::Off);
    std::cout << "PASS response recovery\n";
}
