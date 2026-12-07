#include "Shader.hpp"
#include "exception/Shader.hpp"

#include <fstream>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine::asset
{

void throw_on_fail(std::string msg, GLuint id, bool linking)
{
    int success;
    char info[1024];

    if (linking)
        glGetProgramiv(id, GL_LINK_STATUS, &success);
    else
        glGetShaderiv(id, GL_COMPILE_STATUS, &success);

    if (not success)
    {
        if (linking)
            glGetProgramInfoLog(id, 512, NULL, info);
        else
            glGetShaderInfoLog(id, 512, NULL, info);
        throw ShaderException(msg.append(info));
    }
}

Shader::Shader(std::string vertex, std::string fragment)
{
    std::pmr::vector<std::pair<GLuint, std::string &>> shaders;

    vertex_id = glCreateShader(GL_VERTEX_SHADER);
    fragment_id = glCreateShader(GL_FRAGMENT_SHADER);

    shaders.push_back({vertex_id, vertex});
    shaders.push_back({fragment_id, fragment});

    for (auto &[shader_id, path] : shaders)
    {
        std::string source = from_file(path);
        const char *as_array = source.c_str();

        glShaderSource(shader_id, 1, &as_array, nullptr);

        glCompileShader(shader_id);
        throw_on_fail("Failed to compile shader " + path + ". ", shader_id, false);
    }

    program_id = glCreateProgram();
    for (auto &[shader_id, _] : shaders)
    {
        glAttachShader(program_id, shader_id);
    }
    glLinkProgram(program_id);
    throw_on_fail("Failed to link program. ", program_id, true);

    cache_active_uniforms();

    for (auto &[shader_id, _] : shaders)
    {
        glDeleteShader(shader_id);
    }
}

Shader::~Shader() { glDeleteProgram(program_id); }

void Shader::use() const { glUseProgram(program_id); }

void Shader::set(const std::string &name, const glm::mat4 &M) const
{
    auto it = uniforms.find(name);
    if (it == uniforms.end())
        return;
    glProgramUniformMatrix4fv(program_id, it->second, 1, GL_FALSE, glm::value_ptr(M));
}

void Shader::set(const std::string &name, int val) const
{
    auto it = uniforms.find(name);
    if (it == uniforms.end())
        return;
    glProgramUniform1i(program_id, it->second, val);
}

void Shader::set(const std::string &name, float val) const
{
    auto it = uniforms.find(name);
    if (it == uniforms.end())
        return;
    glProgramUniform1f(program_id, it->second, val);
}

void Shader::set(const std::string &name, const glm::vec2 &v) const
{
    auto it = uniforms.find(name);
    if (it == uniforms.end())
        return;
    glProgramUniform2fv(program_id, it->second, 1, glm::value_ptr(v));
}

void Shader::set(const std::string &name, const glm::vec3 &v) const
{
    auto it = uniforms.find(name);
    if (it == uniforms.end())
        return;
    glProgramUniform3fv(program_id, it->second, 1, glm::value_ptr(v));
}

void Shader::set(const std::string &name, const glm::vec4 &v) const
{
    auto it = uniforms.find(name);
    if (it == uniforms.end())
        return;
    glProgramUniform4fv(program_id, it->second, 1, glm::value_ptr(v));
}

void Shader::set(const std::string &name, const std::vector<glm::vec3> &vectors) const
{
    auto it = uniforms.find(name);
    if (it == uniforms.end())
        return;

    glProgramUniform3fv(
        program_id,
        it->second,
        vectors.size(),
        reinterpret_cast<const float *>(vectors.data())
    );
}

void Shader::cache_active_uniforms()
{
    GLint active_count = 0;
    glGetProgramInterfaceiv(program_id, GL_UNIFORM, GL_ACTIVE_RESOURCES, &active_count);

    const GLenum props[] = {GL_NAME_LENGTH, GL_LOCATION};
    for (GLint i = 0; i < active_count; ++i)
    {
        GLint values[2] = {0, -1};
        glGetProgramResourceiv(program_id, GL_UNIFORM, i, 2, props, 2, nullptr, values);
        if (values[1] < 0)
            continue;

        std::string name(static_cast<size_t>(values[0]), '\0');
        GLsizei length = 0;
        glGetProgramResourceName(program_id, GL_UNIFORM, i, values[0], &length, name.data());
        name.resize(static_cast<size_t>(length));

        if (name.ends_with("[0]"))
            name.resize(name.size() - 3);
        uniforms.emplace(std::move(name), static_cast<unsigned int>(values[1]));
    }
}

std::string Shader::from_file(std::string path)
{
    try
    {
        std::ifstream source(path);
        std::stringstream buff;
        buff << source.rdbuf();
        return buff.str();
    }
    catch (std::ifstream::failure e)
    {
        std::string msg = "Failed to load shader source from file. ";
        throw ShaderException(msg.append(e.what()));
    }
}

} // namespace engine::asset
