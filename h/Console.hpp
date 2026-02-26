#ifndef PROJECT_BASE_V1_1_CONSOLE_HPP
#define PROJECT_BASE_V1_1_CONSOLE_HPP

#include "../lib/console.h"

class Cons{
public:

    static Cons* getInstance();

    static void init();

    static char _getc();

    static void _putc(char c);

private:
    Cons() = default;
};

#endif //PROJECT_BASE_V1_1_CONSOLE_HPP
