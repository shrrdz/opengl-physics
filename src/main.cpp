#include "def.h"
#include "input.h"
#include "screen.h"
#include "render.h"
#include "physics.h"
#include "observer.h"

int main(int argc, char *argv[])
{
    Screen::initialize();
    Physics::initialize();
    Render::initialize();

    while (!glfwWindowShouldClose(Screen::window))
    {
        Input::accept();
        Tick::update();

        Screen::clear();

        Physics::update();

        Observer::update();

        Render::render();

        Screen::swap();
    }

    glfwTerminate();

    return 0;
}
