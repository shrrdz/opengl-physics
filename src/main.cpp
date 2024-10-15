#include "screen.h"

int main(int argc, char *argv[])
{
    Screen::initialize();

    while (!glfwWindowShouldClose(Screen::window))
    {
        Screen::clear();
        Screen::swap();
    }

    glfwTerminate();

    return 0;
}
