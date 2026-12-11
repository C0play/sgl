#include <filesystem>
#include <format>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#include "Composer.hpp"
#include "exception/Shader.hpp"

namespace
{

struct IncludeInfo {
    std::string path;
    unsigned int line_number;
    size_t byte_offset;
    size_t byte_size;
};

std::string make_path(const std::string &filepath, const std::string &includepath)
{
    std::filesystem::path parent = std::filesystem::path(filepath).parent_path();
    std::filesystem::path cwd_relative = parent / includepath;
    return cwd_relative.lexically_normal();
}

std::string load_file(const std::string &path)
{
    try
    {
        std::ifstream source;
        source.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        source.open(path);

        std::stringstream buff;
        buff << source.rdbuf();
        return buff.str();
    }
    catch (const std::ifstream::failure &e)
    {
        std::string msg = std::format("Failed to load shader source from file {}. ", path);
        throw ShaderException(msg.append(e.what()));
    }
}

std::vector<IncludeInfo> parse_includes(const std::string &source)
{
    std::vector<IncludeInfo> includes;
    std::istringstream file(source);

    static const std::regex include_prefix{R"re(^\s*#include)re"};
    static const std::regex include_syntax{
        R"re(^\s*#include\s+(?:"([a-zA-Z0-9._/-]+)"|<([a-zA-Z0-9._/-]+)>)\s*$)re"
    };

    std::string line;
    size_t offset = 0;
    unsigned int line_number = 1;
    while (std::getline(file, line))
    {
        line_number++;

        if (not std::regex_search(line, include_prefix))
        {
            offset += line.size() + 1;
            continue;
        }

        std::smatch matches;
        if (not std::regex_match(line, matches, include_syntax))
        {
            throw ShaderException(std::format("Include statement syntax is invalid: {}", line));
        }

        includes.push_back({
            .path = matches[1].str() + matches[2].str(),
            .line_number = line_number,
            .byte_offset = offset,
            .byte_size = line.size() + 1,
        });
        offset += line.size() + 1;
    }

    return includes;
}

} // namespace

namespace engine::shader
{

Define::Define(const std::string &name, int value) : name(name), value(std::to_string(value)) {}
Define::Define(const std::string &name, float value) : name(name), value(std::format("{}", value))
{
}
Define::Define(const std::string &name) : name(name), value("") {}

std::string Define::to_string() const { return std::format("#define {} {}\n", name, value); }

std::string Composer::build(const Config &config)
{
    std::string res;
    res += std::format("#version {}\n", config.version);
    res += "\n";

    for (const Define &define : config.defines)
    {
        res += define.to_string();
    }
    res += config.defines.empty() ? "" : "\n";

    std::unordered_set<std::string> included_sources;
    std::unordered_set<std::string> active_sources;
    source_names.clear();

    std::string path = std::filesystem::path(config.path).lexically_normal().string();
    return res + _build(path, included_sources, active_sources);
}

std::string Composer::get_name(unsigned int id) const { return source_names[id]; }

std::string Composer::_build(
    const std::string &path,
    std::unordered_set<std::string> &included_sources,
    std::unordered_set<std::string> &active_sources
)
{
    unsigned int current_id = source_names.size();
    source_names.push_back(path);
    active_sources.insert(path);

    std::string header = std::format("#line 1 {}\n", current_id);
    std::string source = load_file(path);

    std::vector<IncludeInfo> includes = parse_includes(source);

    size_t replaced_offset = 0;
    for (auto &include_info : includes)
    {
        std::string resolved_path = make_path(path, include_info.path);

        if (active_sources.contains(resolved_path))
        {
            throw ShaderException(
                std::format(
                    "ERROR: in file {} include statement {} creates a cycle\n",
                    path,
                    resolved_path
                )
            );
        }

        std::string include_contents;
        if (not included_sources.contains(resolved_path))
        {
            include_contents += _build(resolved_path, included_sources, active_sources);
            if (not include_contents.ends_with('\n'))
                include_contents += '\n';
        }

        include_contents += std::format("#line {} {}\n", include_info.line_number, current_id);
        source.replace(
            include_info.byte_offset + replaced_offset,
            include_info.byte_size,
            include_contents
        );
        replaced_offset = replaced_offset - include_info.byte_size + include_contents.size();
    }

    included_sources.insert(path);
    active_sources.erase(path);

    return header + source;
}

} // namespace engine::shader
