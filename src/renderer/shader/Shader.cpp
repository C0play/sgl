#include "Shader.hpp"
#include "exception/Shader.hpp"

#include <fstream>
#include <glm/gtc/type_ptr.hpp>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine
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

void Shader::set_mat4(unsigned int location, const glm::mat4 &M) const
{
    if (!active_uniforms.contains(location))
        return;
    glProgramUniformMatrix4fv(program_id, location, 1, GL_FALSE, glm::value_ptr(M));
}

void Shader::set_int(unsigned int location, int val) const
{
    if (!active_uniforms.contains(location))
        return;
    glProgramUniform1i(program_id, location, val);
}

void Shader::set_float(unsigned int location, float val) const
{
    if (!active_uniforms.contains(location))
        return;
    glProgramUniform1f(program_id, location, val);
}

void Shader::set_vec3(unsigned int location, const glm::vec3 &v) const
{
    if (!active_uniforms.contains(location))
        return;
    glProgramUniform3fv(program_id, location, 1, glm::value_ptr(v));
}

void Shader::set_vec3(unsigned int location, const std::vector<glm::vec3> &data) const
{
    if (!active_uniforms.contains(location))
        return;

    glProgramUniform3fv(
        program_id,
        location,
        data.size(),
        reinterpret_cast<const float *>(data.data())
    );
}

void Shader::cache_active_uniforms()
{
    GLint active_count = 0;
    glGetProgramInterfaceiv(program_id, GL_UNIFORM, GL_ACTIVE_RESOURCES, &active_count);

    const GLenum prop = GL_LOCATION;
    for (GLint i = 0; i < active_count; ++i)
    {
        GLint loc = -1;
        glGetProgramResourceiv(program_id, GL_UNIFORM, i, 1, &prop, 1, nullptr, &loc);
        if (loc >= 0)
            active_uniforms.insert(static_cast<unsigned int>(loc));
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

} // namespace engine
