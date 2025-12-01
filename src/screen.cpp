#include "screen.h"

void Screen::initialize(std::size_t width, std::size_t height) noexcept
{
    glfwInit();

    glfwWindowHint(GLFW_VISIBLE, GL_FALSE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, TITLE, NULL, NULL);

    const GLFWvidmode *mode = glfwGetVideoMode(glfwGetPrimaryMonitor());

    // center the window
    glfwSetWindowPos(window, (mode->width >> 1) - (width >> 1), (mode->height >> 1) - (height >> 1));

    glfwMakeContextCurrent(window);

    glfwSwapInterval(VSYNC);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glewInit();

    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);

    glClearColor(0.1F, 0.1F, 0.1F, 1);

    glfwShowWindow(window);

    glfwSetCursorPos(window, width >> 1, height >> 1);
}

void Screen::clear() noexcept
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Screen::swap() noexcept
{
    glfwSwapBuffers(window);
    glfwPollEvents();
}

std::size_t Screen::width() noexcept
{
    return static_cast<std::size_t>(dimensions().first);
}

std::size_t Screen::height() noexcept
{
    return static_cast<std::size_t>(dimensions().second);
}

float Screen::aspect_ratio() noexcept
{
    const auto [w, h] = dimensions();

    return static_cast<float>(w) / static_cast<float>(h);
}

gla::vec2 Screen::cursor_position() noexcept
{
    // coordinates of the window's top-left corner (relative to the top-left of the screen)
    gla::ivec2 top_left;
    glfwGetWindowPos(window, &top_left.x, &top_left.y);

    // cursor coordinates relative to the window's top-left corner
    gla::dvec2 relative;
    glfwGetCursorPos(window, &relative.x, &relative.y);

    // absolute coordinates of the cursor
    return gla::vec2(static_cast<float>(top_left.x + std::floor(relative.x)), static_cast<float>(top_left.y + std::floor(relative.y)));
}

std::pair<int, int> Screen::dimensions() noexcept
{
    int w, h;

    glfwGetWindowSize(window, &w, &h);

    return std::pair<int, int>(w, h);
}
