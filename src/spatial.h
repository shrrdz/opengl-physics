#pragma once

#include "def.h"

class Spatial
{
public:
    static inline std::vector<Particle *> queried_neighbors;

    static void initialize(float cell_size, std::size_t size);

    static void create(std::span<Particle * const> particles);
    static void query(const gla::vec3 &coordinates);

private:
    static inline float cell_size;
    static inline std::size_t hash_map_size;

    static inline std::unordered_map<int, std::vector<Particle *>> hash_map;

    static std::array<gla::ivec3, 27> offsets;

    [[nodiscard]] static int hash(const gla::ivec3 &grid_coordinates);

    [[nodiscard]] static gla::ivec3 discretized_coordinates(const gla::vec3 &position);
};
