#include "shader.h"

Shader::Shader(const std::filesystem::path &vertex_shader, const std::filesystem::path &fragment_shader)
{
    std::string vert_code, frag_code;
    std::ifstream vert_file, frag_file;

    // ensure that ifstream objects can throw exceptions
    vert_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    frag_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try
    {
        vert_file.open(std::filesystem::path("shaders") / vertex_shader);
        frag_file.open(std::filesystem::path("shaders") / fragment_shader);

        // store the contents of both files into string streams
        std::stringstream vert_stream { std::stringstream { } << vert_file.rdbuf() };
        std::stringstream frag_stream { std::stringstream { } << frag_file.rdbuf() };

        vert_file.close();
        frag_file.close();

        vert_code = vert_stream.str();
        frag_code = frag_stream.str();
    }
    catch ([[maybe_unused]] const std::ifstream::failure &error)
    {
        std::cout << "error: failed to load shader file '" << (vert_file.fail() ? vertex_shader.string() : fragment_shader.string()) << "'" << std::endl;
    }

    const char * const vert_shader_code = vert_code.c_str();
    const char * const frag_shader_code = frag_code.c_str();

    const unsigned int vert = glCreateShader(GL_VERTEX_SHADER);
    const unsigned int frag = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(vert, 1, &vert_shader_code, NULL);
    glShaderSource(frag, 1, &frag_shader_code, NULL);

    glCompileShader(vert);
    glCompileShader(frag);

    // shader program
    id = glCreateProgram();

    glAttachShader(id, vert);
    glAttachShader(id, frag);

    glLinkProgram(id);

    glDeleteShader(vert);
    glDeleteShader(frag);
}

void Shader::use() const noexcept
{
    glUseProgram(id);
}

void Shader::set(std::string_view name, bool value) const
{
    glUniform1i(get_uniform_location(name), static_cast<int>(value));
}

void Shader::set(std::string_view name, int value) const
{
    glUniform1i(get_uniform_location(name), value);
}

void Shader::set(std::string_view name, float value) const
{
    glUniform1f(get_uniform_location(name), value);
}

void Shader::set(std::string_view name, const gla::vec2 &vector) const
{
    glUniform2fv(get_uniform_location(name), 1, &vector[0]);
}

void Shader::set(std::string_view name, const gla::vec3 &vector) const
{
    glUniform3fv(get_uniform_location(name), 1, &vector[0]);
}

void Shader::set(std::string_view name, const gla::vec4 &vector) const
{
    glUniform4fv(get_uniform_location(name), 1, &vector[0]);
}

void Shader::set(std::string_view name, const gla::mat2x2 &matrix) const
{
    glUniformMatrix2fv(get_uniform_location(name), 1, GL_FALSE, &matrix[0][0]);
}

void Shader::set(std::string_view name, const gla::mat3x3 &matrix) const
{
    glUniformMatrix3fv(get_uniform_location(name), 1, GL_FALSE, &matrix[0][0]);
}

void Shader::set(std::string_view name, const gla::mat4x4 &matrix) const
{
    glUniformMatrix4fv(get_uniform_location(name), 1, GL_FALSE, &matrix[0][0]);
}

int Shader::get_uniform_location(std::string_view name) const
{
    // a negative one has been chosen due to it being a sentinel value
    // for non-valid uniforms (avoid overwriting existing ones when inserting)
    const int placeholder = -1;

    // if the key exists, return false,
    // if the key doesn't exist, insert it with a placeholder value and return true
    const auto [iterator, inserted] = uniforms.try_emplace(name.data(), placeholder);

    // if the key was just inserted, set it's location, otherwise just return it
    return inserted ? iterator->second = glGetUniformLocation(id, name.data()) : iterator->second;
}
