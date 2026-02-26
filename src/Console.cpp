#include "../h/Console.hpp"


Cons *Cons::getInstance() {
    static Cons instance;
    return &instance;
}

void Cons::init() {
    (void)getInstance();
}

char Cons::_getc() {
    return __getc();
}

void Cons::_putc(char c) {
    __putc(c);
}