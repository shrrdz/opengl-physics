#include "grid.h"

Grid::Grid(std::size_t width, std::size_t height, float spacing)
    : width(width)
    , height(height)
{
    vertices.reserve(width * height);
    indices.reserve(3 * 2 * (width - 1) * (height - 1));

    for (auto y{0uz}; y < height; y++)
    {
        for (auto x{0uz}; x < width; x++)
        {
            vertices.emplace_back
            (
                gla::vec3(x * spacing - ((width - 1) * spacing) * 0.5F, 0, y * spacing - ((height - 1) * spacing) * 0.5F),
                gla::vec3::up(),
                gla::vec2(static_cast<float>(x) / static_cast<float>(width - 1), static_cast<float>(y) / static_cast<float>(height - 1))
            );
        }
    }

    for (auto y{0uz}; y < height - 1; y++)
    {
        const std::size_t offset = y * width;

        for (auto x{0uz}; x < width - 1; x++)
        {
            indices.push_back(static_cast<unsigned int>(x + width + offset));
            indices.push_back(static_cast<unsigned int>(x + 1 + offset));
            indices.push_back(static_cast<unsigned int>(x + offset));

            indices.push_back(static_cast<unsigned int>(x + 1 + offset));
            indices.push_back(static_cast<unsigned int>(x + width + offset));
            indices.push_back(static_cast<unsigned int>(x + width + 1 + offset));
        }
    }
}
