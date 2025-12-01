#pragma once

#ifndef __INPUT_H__
#define __INPUT_H__

#include "def.h"

class Input
{
public:
    static void accept() noexcept;

    [[nodiscard]] static bool key_hold(int key) noexcept;
    [[nodiscard]] static bool key_press(int key) noexcept;
    [[nodiscard]] static bool key_release(int key) noexcept;

    [[nodiscard]] static bool cursor_enabled() noexcept;

private:
    static inline std::unordered_map<int, bool> previous_key_states;

    static void mouse_look() noexcept;
};

#endif // __INPUT_H__
