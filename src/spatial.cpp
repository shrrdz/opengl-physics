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

int Spatial::hash(const gla::ivec3 &grid_coordinates)
{
    // large prime numbers are used here to reduce the possibility of clustering of the coordinate values
    const int hash = (grid_coordinates.x * 71046509) ^ (grid_coordinates.y * 13375469) ^ (grid_coordinates.z * 93714853);

    // ensure the generated hash is within the bounds of the hash table
    return std::abs(hash) % hash_map_size;
}

gla::ivec3 Spatial::discretized_coordinates(const gla::vec3 &position)
{
    return gla::ivec3(static_cast<int>(std::floor(position.x / cell_size)), static_cast<int>(std::floor(position.y / cell_size)), static_cast<int>(std::floor(position.z / cell_size)));
}

void Spatial::initialize(float cell_size, std::size_t size)
{
    Spatial::cell_size = cell_size;
    Spatial::hash_map_size = size;

    hash_map.reserve(hash_map_size);
}

void Spatial::create(std::span<Particle * const> particles)
{
    hash_map.clear();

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
        const int key = hash(grid_coordinates + offset);

        if (auto iterator = hash_map.find(key); iterator != hash_map.end())
        {
            // if the hash exists, add the particles contained in that cell as neighbors
            queried_neighbors.insert(queried_neighbors.end(), iterator->second.begin(), iterator->second.end());
        }
    }
}
