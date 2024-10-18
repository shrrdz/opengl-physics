#include "shader.h"

Shader::Shader() : id(0) { };

void Shader::load(const std::string &path)
{
    std::string vert_code, frag_code;
    std::ifstream vert_file, frag_file;

    // ensure that ifstream objects can throw exceptions
    vert_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    frag_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try
    {
        vert_file.open("shaders/" + path + ".vert");
        frag_file.open("shaders/" + path + ".frag");

        // store the contents of both files into string streams
        std::stringstream vert_stream { std::stringstream { } << vert_file.rdbuf() };
        std::stringstream frag_stream { std::stringstream { } << frag_file.rdbuf() };

        vert_file.close();
        frag_file.close();

        vert_code = vert_stream.str();
        frag_code = frag_stream.str();
    }
    catch (const std::ifstream::failure &error)
    {
        std::cout << "error: failed to load shader file '" << path << (vert_file.fail() ? ".vert" : ".frag") << "'" << std::endl;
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

void Shader::use() const
{
    glUseProgram(id);
}

void Shader::set(const char *name, const bool value) const
{
    glUniform1i(glGetUniformLocation(id, name), static_cast<int>(value));
}

void Shader::set(const char *name, const int value) const
{
    glUniform1i(glGetUniformLocation(id, name), value);
}

void Shader::set(const char *name, const float value) const
{
    glUniform1f(glGetUniformLocation(id, name), value);
}

void Shader::set(const char *name, const gla::vec2 &vector) const
{
    glUniform2fv(glGetUniformLocation(id, name), 1, &vector[0]);
}

void Shader::set(const char *name, const gla::vec3 &vector) const
{
    glUniform3fv(glGetUniformLocation(id, name), 1, &vector[0]);
}

void Shader::set(const char *name, const gla::vec4 &vector) const
{
    glUniform4fv(glGetUniformLocation(id, name), 1, &vector[0]);
}

void Shader::set(const char *name, const gla::mat2x2 &matrix) const
{
    glUniformMatrix2fv(glGetUniformLocation(id, name), 1, GL_FALSE, &matrix[0][0]);
}

void Shader::set(const char *name, const gla::mat3x3 &matrix) const
{
    glUniformMatrix3fv(glGetUniformLocation(id, name), 1, GL_FALSE, &matrix[0][0]);
}

void Shader::set(const char *name, const gla::mat4x4 &matrix) const
{
    glUniformMatrix4fv(glGetUniformLocation(id, name), 1, GL_FALSE, &matrix[0][0]);
}
