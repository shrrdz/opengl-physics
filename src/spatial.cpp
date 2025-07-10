#include "spatial.h"

std::array<gla::ivec3, 27> Spatial::offsets =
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

unsigned int Spatial::hash(const gla::ivec3 &grid_coordinates)
{
    // large prime numbers are used here to reduce the possibility of clustering of the coordinate values
    const unsigned int hash = (grid_coordinates.x * 71046509) ^ (grid_coordinates.y * 13375469) ^ (grid_coordinates.z * 93714853);

    // ensure the generated hash is within the bounds of the hash table
    return (hash & bitmask);
}

gla::ivec3 Spatial::discretized_coordinates(const gla::vec3 &position)
{
    return gla::ivec3(static_cast<int>(std::floor(position.x / cell_size)), static_cast<int>(std::floor(position.y / cell_size)), static_cast<int>(std::floor(position.z / cell_size)));
}

void Spatial::initialize(std::size_t size)
{
    // round up to the next power of two, so that the bitmask hashing can be used
    const unsigned int rounded_size = std::bit_ceil(static_cast<unsigned int>(size));

    bitmask = rounded_size - 1;

    hash_map.resize(rounded_size);
}

void Spatial::create(std::span<Particle * const> particles, float cell_size)
{
    Spatial::cell_size = cell_size;

    for (auto &bucket : hash_map)
    {
        bucket.clear();
    }

    for (const auto &particle : particles)
    {
        const gla::ivec3 grid_coordinates = discretized_coordinates(particle->current_position);

        hash_map[hash(grid_coordinates)].push_back(particle);
    }
}

void Spatial::query(const gla::vec3 &coordinates)
{
    queried_neighbors.clear();

    const gla::ivec3 grid_coordinates = discretized_coordinates(coordinates);

    for (const gla::ivec3 &offset : offsets)
    {
        const unsigned int key = hash(grid_coordinates + offset);

        const auto &bucket = hash_map[key];

        queried_neighbors.insert(queried_neighbors.end(), bucket.begin(), bucket.end());
    }
}
