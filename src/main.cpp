#include "screen.h"
#include "render.h"

int main(int argc, char *argv[])
{
    Screen::initialize();
    Render::initialize();

    while (!glfwWindowShouldClose(Screen::window))
    {
        Screen::clear();

        Render::render();

        Screen::swap();
    }

    glfwTerminate();

    return 0;
}
