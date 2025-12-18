#pragma once

#ifndef __PLATONIC_H__
#define __PLATONIC_H__

#include "def.h"

namespace Platonic
{
    template <typename T>
    concept Solid = requires
    {
        { T::edge_length } -> std::convertible_to<float>;
        { T::vertices } -> std::ranges::sized_range;
        { T::edges } -> std::ranges::sized_range;
    };

    struct Tetrahedron
    {
        static constexpr float edge_length = 3.0F;

        static constexpr std::array<gla::vec3, 4> vertices =
        {{
            {  1,  1,  1 },
            {  1, -1, -1 },
            { -1,  1, -1 },
            { -1, -1,  1 },
        }};

        static constexpr std::array<std::pair<unsigned int, unsigned int>, 6> edges =
        {{
            { 0, 1 }, { 0, 2 }, { 0, 3 },
            { 1, 2 }, { 1, 3 }, { 2, 3 },
        }};
    };

    struct Octahedron
    {
        static constexpr float edge_length = 3.0F;

        static constexpr std::array<gla::vec3, 6> vertices =
        {{
            { 0, 0,  1 },
            { 0, 0, -1 },

            { 0,  1, 0 },
            { 0, -1, 0 },

            {  1, 0, 0 },
            { -1, 0, 0 },
        }};

        static constexpr std::array<std::pair<unsigned int, unsigned int>, 12> edges =
        {{
            { 0, 2 }, { 0, 3 }, { 0, 4 }, { 0, 5 },
            { 1, 2 }, { 1, 3 }, { 1, 4 }, { 1, 5 },
            { 2, 4 }, { 2, 5 },
            { 3, 4 }, { 3, 5 },
        }};
    };

    struct Icosahedron
    {
        static constexpr float edge_length = 3.0F;

        static constexpr std::array<gla::vec3, 12> vertices =
        {{
            { 0,  1,  gla::phi<float>() },
            { 0,  1, -gla::phi<float>() },
            { 0, -1,  gla::phi<float>() },
            { 0, -1, -gla::phi<float>() },

            {  1,  gla::phi<float>(), 0 },
            {  1, -gla::phi<float>(), 0 },
            { -1,  gla::phi<float>(), 0 },
            { -1, -gla::phi<float>(), 0 },

            {  gla::phi<float>(), 0,  1 },
            {  gla::phi<float>(), 0, -1 },
            { -gla::phi<float>(), 0,  1 },
            { -gla::phi<float>(), 0, -1 },
        }};

        static constexpr std::array<std::pair<unsigned int, unsigned int>, 30> edges =
        {{
            {  0,  2 }, { 0,  4 }, { 0, 6 }, { 0,  8 }, { 0, 10 },
            {  1,  3 }, { 1,  4 }, { 1, 6 }, { 1,  9 }, { 1, 11 },
            {  2,  5 }, { 2,  7 }, { 2, 8 }, { 2, 10 },
            {  3,  5 }, { 3,  7 }, { 3, 9 }, { 3, 11 },
            {  4,  6 }, { 4,  8 }, { 4, 9 },
            {  5,  7 }, { 5,  8 }, { 5, 9 },
            {  6, 10 }, { 6, 11 },
            {  7, 10 }, { 7, 11 },
            {  8,  9 },
            { 10, 11 },
        }};
    };
}

#endif // __PLATONIC_H__
