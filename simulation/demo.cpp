#include "assistant_logic.h"
#include <iostream>

void show(const assistant::Model& m) {
    std::cout << m.display() << " | LEDs: " << m.led(1) << m.led(2) << m.led(3) << '\n';
}

int main() {
    assistant::Model m;
    show(m);
    m.power(true);
    show(m);
    m.command("hey assistant");
    show(m);
    m.command("hello");
    show(m);
    m.response_finished();
    m.command("turn on LED1");
    show(m);
    m.response_finished();
    show(m);
    m.power(false);
    show(m);
}
