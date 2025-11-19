#pragma once

#ifndef __INPUT_H__
#define __INPUT_H__

#include "def.h"

class Input
{
public:
    static void accept();

    [[nodiscard]] static bool key_hold(int key);
    [[nodiscard]] static bool key_press(int key);
    [[nodiscard]] static bool key_release(int key);

    [[nodiscard]] static bool cursor_enabled();

private:
    static inline std::unordered_map<int, bool> previous_key_states;

    static void mouse_look();
};

#endif // __INPUT_H__
