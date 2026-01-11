#pragma once

#ifndef __SPATIAL_H__
#define __SPATIAL_H__

#include "def.h"

class Spatial
{
public:
    static inline float cell_size;

    static void initialize(std::size_t size);

    static void create(std::span<Particle * const> particles, float cell_size);

    [[nodiscard]] static std::span<std::size_t> query(const gla::vec3 &coordinates);

private:
    static inline unsigned int bitmask;

    static inline std::vector<std::size_t> query_result;

    static inline std::vector<std::vector<std::size_t>> hash_map;

    static constexpr std::array<gla::ivec3, 27> offsets =
    {{
        // front layer
        { -1,  0, -1 }, { 0,  0, -1 }, { 1,  0, -1 },
        { -1,  1, -1 }, { 0,  1, -1 }, { 1,  1, -1 },
        { -1, -1, -1 }, { 0, -1, -1 }, { 1, -1, -1 },

        // center layer
        { -1,  0,  0 }, { 0,  0,  0 }, { 1,  0,  0 },
        { -1,  1,  0 }, { 0,  1,  0 }, { 1,  1,  0 },
        { -1, -1,  0 }, { 0, -1,  0 }, { 1, -1,  0 },

        // back layer
        { -1,  0,  1 }, { 0,  0,  1 }, { 1,  0,  1 },
        { -1,  1,  1 }, { 0,  1,  1 }, { 1,  1,  1 },
        { -1, -1,  1 }, { 0, -1,  1 }, { 1, -1,  1 },
    }};

    [[nodiscard]] static unsigned int hash(const gla::ivec3 &grid_coordinates) noexcept;

    [[nodiscard]] static gla::ivec3 discretized_coordinates(const gla::vec3 &position) noexcept;
};

#endif // __SPATIAL_H__
