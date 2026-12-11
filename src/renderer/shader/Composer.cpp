#include "Composer.hpp"
#include <format>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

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
        throw std::runtime_error(msg.append(e.what()));
    }
}

std::vector<IncludeInfo> parse_includes(const std::string &source)
{
    std::vector<IncludeInfo> includes;
    std::istringstream file(source);

    const std::string include_statement = "#include ";

    std::string line;
    size_t offset = 0;
    while (std::getline(file, line))
    {
        if (not line.starts_with(include_statement))
        {
            offset += line.size() + 1;
            continue;
        }

        if (not(line[(include_statement.size())] == '"' and line[line.size() - 1] == '"') and
            not(line[include_statement.size()] == '<' and line[line.size() - 1] == '>'))
        {
            throw std::invalid_argument(
                std::format(
                    "Include statement paths have to be enclosed in <> or \"\" characters ('{}')",
                    line
                )
            );
        }

        includes.push_back({
            .path = line.substr(
                include_statement.size() + 1,
                line.size() - include_statement.size() - 2
            ),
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
    res += _build(main, included_sources);

    return res;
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

    for (auto &include_info : includes)
    {
        if (included_sources.contains(include_info.path))
        {
            source.replace(include_info.offset, include_info.size, "");
            continue;
        }

        source_names.push_back(include_info.path);
        included_sources.insert(include_info.path);

        std::string include_contents = std::format("#line 0 {}\n", source_names.size() - 1);
        include_contents += _build(include_info.path, included_sources);
        include_contents += std::format("#line 0 {}\n", parent_id);

        source.replace(include_info.offset, include_info.size, include_contents);
    }

    return source;
}

} // namespace engine::shader
