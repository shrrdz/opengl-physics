#include "def.h"
#include "input.h"
#include "screen.h"
#include "render.h"
#include "physics.h"
#include "observer.h"

int main([[maybe_unused]] int argc, [[maybe_unused]] const char *argv[])
{
    Screen::initialize(1024, 768);

    Render::initialize();
    Physics::initialize();

    while (!glfwWindowShouldClose(Screen::window))
    {
        Input::accept();

        Tick::update();

        Tick::unprocessed += Tick::delta;

        while (Tick::unprocessed >= Tick::fixed_delta)
        {
            Physics::update();

            Tick::unprocessed -= Tick::fixed_delta;
        }

        Observer::update();

        Screen::clear();

        Render::render();

        Screen::swap();
    }

    glfwTerminate();

    return 0;
}
