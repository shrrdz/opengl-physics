#pragma once

#include "def.h"

class Physics
{
public:
    static inline Object object;

    static void initialize();

    static void apply_gravity();
};
