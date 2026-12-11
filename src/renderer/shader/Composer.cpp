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
    size_t offset;
    size_t size;
};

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
    catch (std::ifstream::failure e)
    {
        std::string msg = std::format("Failed to load shader source from file {}. ", path);
        throw ShaderException(msg.append(e.what()));
    }
}

std::vector<IncludeInfo> parse_includes(const std::string &source)
{
    std::vector<IncludeInfo> includes;
    std::istringstream file(source);

    const std::string include_statement = "#include ";
    std::regex include_pattern{
        R"re(^#include\s+(?:"([a-zA-Z0-9._/-]+)"|<([a-zA-Z0-9._/-]+)>)\s*$)re"
    };

    std::string line;
    size_t offset = 0;
    while (std::getline(file, line))
    {
        if (not line.starts_with(include_statement))
        {
            offset += line.size() + 1;
            continue;
        }

        std::smatch matches;
        if (not std::regex_search(line, matches, include_pattern))
        {
            throw ShaderException(std::format("Include statement syntax is invalid: {}", line));
        }

        includes.push_back({
            .path = matches[1].str() + matches[2].str(),
            .offset = offset,
            .size = line.size() + 1,
        });
        offset += line.size() + 1;
    }

    return includes;
}

} // namespace

namespace engine::shader
{

Define::Define(const std::string &name, int value) : name(name), value(std::to_string(value)) {}
Define::Define(const std::string &name, float value) : name(name), value(std::to_string(value)) {}
std::string Define::to_string() const { return std::format("#define {} {}\n", name, value); }

std::string
ShaderComposer::build(const std::string &main, const std::vector<Define> &defines, int version)
{
    std::string res = std::format("#version {}\n", version);
    res += "\n";

    for (const Define &define : defines)
    {
        res += define.to_string();
    }
    res += defines.empty() ? "" : "\n";

    std::unordered_set<std::string> included_sources;

    included_sources.insert(main);
    source_names.push_back(main);

    return res + _build(main, included_sources);
}

std::string ShaderComposer::get_name(unsigned int id) const { return source_names[id]; }

std::string
ShaderComposer::_build(const std::string &path, std::unordered_set<std::string> &included_sources)
{
    std::string source = load_file(path);

    std::vector<IncludeInfo> includes = parse_includes(source);

    if (includes.empty())
    {
        return source;
    }

    unsigned int parent_id = source_names.size() - 1;
    size_t replaced_offset = 0;
    for (auto &include_info : includes)
    {
        std::string include_contents = "";
        if (not included_sources.contains(include_info.path))
        {
            source_names.push_back(include_info.path);
            included_sources.insert(include_info.path);

            include_contents += std::format("#line 0 {}\n", source_names.size() - 1);
            include_contents += _build(include_info.path, included_sources);
            include_contents += std::format("#line {} {}\n", includes.size() + 1, parent_id);
        }

        source.replace(include_info.offset + replaced_offset, include_info.size, include_contents);
        replaced_offset = replaced_offset - include_info.size + include_contents.size();
    }

    return source;
}

} // namespace engine::shader
