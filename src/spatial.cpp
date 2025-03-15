#include "spatial.h"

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

void Spatial::initialize(std::size_t cell_size, std::size_t size)
{
    Spatial::cell_size = cell_size;
    Spatial::hash_map_size = size;

    hash_map.reserve(hash_map_size);
}

void Spatial::create(std::span<Particle> particles)
{
    hash_map.clear();

    for (auto &particle : particles)
    {
        const gla::ivec3 grid_coordinates = discretized_coordinates(particle.current_position);

        hash_map[hash(grid_coordinates)].push_back(&particle);
    }
}

void Spatial::query(const gla::vec3 &coordinates)
{
    queried_neighbors.clear();

    const gla::ivec3 grid_coordinates = discretized_coordinates(coordinates);

    const int range = 1;

    for (int x = -range; x <= range; x++)
    {
        for (int y = -range; y <= range; y++)
        {
            for (int z = -range; z <= range; z++)
            {
                const gla::ivec3 offset = gla::ivec3(x, y, z);

                const int key = hash(grid_coordinates + offset);

                if (auto iterator = hash_map.find(key); iterator != hash_map.end())
                {
                    // if the hash exists, add the particles contained in that cell as neighbors
                    queried_neighbors.insert(queried_neighbors.end(), iterator->second.begin(), iterator->second.end());
                }
            }
        }
    }
}
