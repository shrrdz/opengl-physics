#include "def.h"
#include "input.h"
#include "screen.h"
#include "render.h"
#include "observer.h"

int main(int argc, char *argv[])
{
    Screen::initialize();
    Render::initialize();

    while (!glfwWindowShouldClose(Screen::window))
    {
        Input::accept();
        Tick::update();

        Observer::update();

        Screen::clear();

        Render::render();

        Screen::swap();
    }

    glfwTerminate();

    return 0;
}
