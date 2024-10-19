#include "def.h"
#include "screen.h"
#include "render.h"

int main(int argc, char *argv[])
{
    Screen::initialize();
    Render::initialize();

    while (!glfwWindowShouldClose(Screen::window))
    {
        Tick::update();

        Screen::clear();

        Render::render();

        Screen::swap();
    }

    glfwTerminate();

    return 0;
}
