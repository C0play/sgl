#include "Shader.hpp"
#include "exception/Shader.hpp"
#include "renderer/shader/Composer.hpp"

#include <cstdlib>
#include <glm/gtc/type_ptr.hpp>
#include <print>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine::asset
{

void throw_on_compile(std::string msg, GLuint id, shader::ShaderComposer *composer)
{
    int success;
    char info[1024];

    glGetShaderiv(id, GL_COMPILE_STATUS, &success);

    if (not success)
    {
        glGetShaderInfoLog(id, 512, NULL, info);

        std::istringstream inf_stream(info);
        std::string line;
        std::string parsed_info = "";
        while (std::getline(inf_stream, line))
        {
            unsigned int id = std::stoul(line);
            line.replace(0, 1, composer->get_name(id));
            parsed_info += line + "\n";
            std::print("DEBUG: replacing id {} with {}\n", id, composer->get_name(id));
        }

        throw ShaderException(msg.append(parsed_info));
    }
}

void throw_on_link(std::string msg, GLuint id)
{
    int success;
    char info[1024];
    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (not success)
    {
        glGetProgramInfoLog(id, 512, NULL, info);
        throw ShaderException(msg.append(info));
    }
}

Shader::Shader(
    std::string vertex,
    std::string fragment,
    std::vector<shader::Define> vertex_defines,
    std::vector<shader::Define> fragment_defines
)
{
    std::vector<
        std::tuple<GLuint, shader::ShaderComposer *, std::vector<shader::Define> *, std::string>>
        shaders;

    vertex_id = glCreateShader(GL_VERTEX_SHADER);
    fragment_id = glCreateShader(GL_FRAGMENT_SHADER);

    shaders.push_back({
        vertex_id,
        &vertex_composer,
        &vertex_defines,
        vertex,
    });
    shaders.push_back({
        fragment_id,
        &fragment_composer,
        &fragment_defines,
        fragment,
    });

    for (auto &[shader_id, composer, defines, path] : shaders)
    {
        std::string source = composer->build(path, *defines, 460);
        const char *as_array = source.c_str();
        glShaderSource(shader_id, 1, &as_array, nullptr);

        glCompileShader(shader_id);
        throw_on_compile("Failed to compile shader " + path + ":\n", shader_id, composer);
    }

    program_id = glCreateProgram();
    for (auto &[shader_id, _, _, _] : shaders)
    {
        glAttachShader(program_id, shader_id);
    }
    glLinkProgram(program_id);
    throw_on_link("Failed to link program:\n", program_id);

    cache_active_uniforms();

    for (auto &[shader_id, _, _, _] : shaders)
    {
        glDeleteShader(shader_id);
    }
}

Shader::~Shader() { glDeleteProgram(program_id); }

void Shader::use() const { glUseProgram(program_id); }

void Shader::set(unsigned int location, const glm::mat4 &M) const
{
    glProgramUniformMatrix4fv(program_id, location, 1, GL_FALSE, glm::value_ptr(M));
}

void Shader::set(unsigned int location, int val) const
{
    glProgramUniform1i(program_id, location, val);
}

void Shader::set(unsigned int location, float val) const
{
    glProgramUniform1f(program_id, location, val);
}

void Shader::set(unsigned int location, const glm::vec2 &v) const
{
    glProgramUniform2fv(program_id, location, 1, glm::value_ptr(v));
}

void Shader::set(unsigned int location, const glm::vec3 &v) const
{
    glProgramUniform3fv(program_id, location, 1, glm::value_ptr(v));
}

void Shader::set(unsigned int location, const glm::vec4 &v) const
{
    glProgramUniform4fv(program_id, location, 1, glm::value_ptr(v));
}

void Shader::set(unsigned int location, const std::vector<glm::vec3> &vectors) const
{
    glProgramUniform3fv(
        program_id,
        location,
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

} // namespace engine::asset
