#include "marching.h"
#include "physics.h"
#include "spatial.h"

void Marching::initialize(const gla::vec3 &grid_origin, const gla::vec3 &grid_size)
{
    const float grid_resolution_factor = 2.0F;

    grid_resolution = gla::vec3(grid_size * grid_resolution_factor) + gla::vec3(1, 1, 1);

    grid_min = grid_origin - grid_size * 0.5F;
    grid_max = grid_origin + grid_size * 0.5F;

    voxel_size = 1.0F / grid_resolution_factor;

    grid_bounds_lower = grid_min + gla::vec3(voxel_size);
    grid_bounds_upper = grid_max - gla::vec3(voxel_size);

    field.reserve(grid_resolution.x * grid_resolution.y * grid_resolution.z);
}

void Marching::run(Mesh &mesh)
{
    field.clear();
    vertices.clear();

    for (auto z{0uz}; z < grid_resolution.z; z++)
    {
        for (auto y{0uz}; y < grid_resolution.y; y++)
        {
            for (auto x{0uz}; x < grid_resolution.x; x++)
            {
                const gla::vec3 coordinates = grid_min + gla::vec3(x, y, z) * voxel_size;

                field.push_back(surface_function(coordinates));
            }
        }
    }

    for (auto z{0uz}; z < grid_resolution.z - 1; z++)
    {
        for (auto y{0uz}; y < grid_resolution.y - 1; y++)
        {
            for (auto x{0uz}; x < grid_resolution.x - 1; x++)
            {
                const gla::vec3 coordinates = grid_min + gla::vec3(x, y, z) * voxel_size;

                march(gla::ivec3(x, y, z), coordinates);
            }
        }
    }

    mesh.update(vertices);
}

void Marching::march(const gla::ivec3 &grid_coordinates, const gla::vec3 &coordinates)
{
    auto sample_field = [&](int x, int y, int z) -> float
    {
        const std::size_t index = x + y * grid_resolution.x + z * grid_resolution.x * grid_resolution.y;

        return field[index];
    };

    auto corner_gradient = [&](const gla::ivec3 &corner) -> gla::vec3
    {
        return
        {
            sample_field(corner.x + 1, corner.y,     corner.z    ) - sample_field(corner.x - 1, corner.y,     corner.z    ),
            sample_field(corner.x,     corner.y + 1, corner.z    ) - sample_field(corner.x,     corner.y - 1, corner.z    ),
            sample_field(corner.x,     corner.y,     corner.z + 1) - sample_field(corner.x,     corner.y,     corner.z - 1)
        };
    };

    auto cube_config_index = [&](std::span<const float, 8> cube_corners) -> int
    {
        int index = 0b00000000;

        for (auto i{0uz}; i < cube_corners.size(); i++)
        {
            // if the sampled coordinates of the cube's corner are negative,
            // the corner is inside of the surface (positive coordinates indicate the corner is outside)
            const bool inside = std::signbit(cube_corners[i]);

            // if the corner is inside of the surface, flip the according byte from zero to one,
            // giving the index of the correct triangulation contained in the predefined lookup table
            index |= (inside << i);
        }

        return index;
    };

    // grid coordinates of the corners of the current cube
    std::array<gla::ivec3, 8> cube_corners_grid =
    {{
        { grid_coordinates.x,     grid_coordinates.y,     grid_coordinates.z + 1 }, { grid_coordinates.x + 1, grid_coordinates.y,     grid_coordinates.z + 1 },
        { grid_coordinates.x + 1, grid_coordinates.y + 1, grid_coordinates.z + 1 }, { grid_coordinates.x,     grid_coordinates.y + 1, grid_coordinates.z + 1 },
        { grid_coordinates.x,     grid_coordinates.y,     grid_coordinates.z     }, { grid_coordinates.x + 1, grid_coordinates.y,     grid_coordinates.z     },
        { grid_coordinates.x + 1, grid_coordinates.y + 1, grid_coordinates.z     }, { grid_coordinates.x,     grid_coordinates.y + 1, grid_coordinates.z     },
    }};

    // sampled corners of the current cube, each represented as a scalar
    std::array<float, 8> cube_corners_sampled =
    {
        sample_field(cube_corners_grid[0].x, cube_corners_grid[0].y, cube_corners_grid[0].z), sample_field(cube_corners_grid[1].x, cube_corners_grid[1].y, cube_corners_grid[1].z),
        sample_field(cube_corners_grid[2].x, cube_corners_grid[2].y, cube_corners_grid[2].z), sample_field(cube_corners_grid[3].x, cube_corners_grid[3].y, cube_corners_grid[3].z),
        sample_field(cube_corners_grid[4].x, cube_corners_grid[4].y, cube_corners_grid[4].z), sample_field(cube_corners_grid[5].x, cube_corners_grid[5].y, cube_corners_grid[5].z),
        sample_field(cube_corners_grid[6].x, cube_corners_grid[6].y, cube_corners_grid[6].z), sample_field(cube_corners_grid[7].x, cube_corners_grid[7].y, cube_corners_grid[7].z),
    };

    const std::array<int, 15> &triangulation = triangulations[cube_config_index(cube_corners_sampled)];

    for (const int edge_index : triangulation)
    {
        if (edge_index == -1)
        {
            break;
        }

        const unsigned int corner_first_index = edges[edge_index].first;
        const unsigned int corner_second_index = edges[edge_index].second;

        const float corner_first_sampled = cube_corners_sampled[corner_first_index];
        const float corner_second_sampled = cube_corners_sampled[corner_second_index];

        // interpolation coefficient
        const float t = (0.0F - corner_first_sampled) / (corner_second_sampled - corner_first_sampled);

        // world coordinates of the current edge's vertices
        const gla::vec3 corner_coordinates_first = coordinates + corners[corner_first_index] * voxel_size;
        const gla::vec3 corner_coordinates_second = coordinates + corners[corner_second_index] * voxel_size;

        const gla::vec3 vertex_position = gla::lerp(corner_coordinates_first, corner_coordinates_second, t);
        const gla::vec3 vertex_normal = gla::lerp(corner_gradient(cube_corners_grid[corner_first_index]), corner_gradient(cube_corners_grid[corner_second_index]), t);

        vertices.emplace_back(vertex_position, vertex_normal.normalized(), gla::vec2::zero());
    }
}

float Marching::surface_function(const gla::vec3 &coordinates)
{
    // if the coordinate is at the edge of the grid's bounds, render it anyway
    if (coordinates.x <= grid_bounds_lower.x || coordinates.y <= grid_bounds_lower.y || coordinates.z <= grid_bounds_lower.z ||
        coordinates.x >= grid_bounds_upper.x || coordinates.y >= grid_bounds_upper.y || coordinates.z >= grid_bounds_upper.z)
    {
        return iso_value;
    }

    float density = 0.0F;

    const float smoothing_radius = 2.0F;

    const float norm = 315.0F / (64.0F * gla::pi<float>() * std::pow(smoothing_radius, 9.0F));

    for (std::size_t index : Spatial::query(coordinates))
    {
        const float squared_distance = (Physics::particles[index]->current_position - coordinates).squared_length();

        if (squared_distance > smoothing_radius * smoothing_radius)
        {
            continue;
        }

        const float distance = std::sqrt(squared_distance);

        // poly6 smoothing kernel
        const float influence = norm * std::pow(smoothing_radius * smoothing_radius - distance * distance, 3.0F);

        density += influence * Physics::particles[index]->mass;
    }

    return iso_value - density;
}
