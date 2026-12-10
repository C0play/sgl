#include "Composer.hpp"
#include <format>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{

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

std::vector<std::string> parse_includes(const std::string &source)
{
    std::vector<std::string> includes;
    std::istringstream file(source);

    std::string include_statement = "#include ";
    std::string line;
    while (std::getline(file, line))
    {
        if (not line.starts_with(include_statement))
        {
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
        includes.push_back(
            line.substr(include_statement.size() + 1, line.size() - include_statement.size() - 2)
        );
    }

    return includes;
}

void replace_include(
    std::string &source_file, const std::string &include_path, const std::string &include_file
)
{
    std::istringstream source_stream(source_file);
    std::string line;

    size_t offset = 0;
    while (std::getline(source_stream, line))
    {
        if (not line.contains(include_path))
        {
            offset += line.size() + 1;
            continue;
        }

        source_file.replace(offset, line.size() + 1, include_file);
        return;
    }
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
    res += _build(main, included_sources);

    return res;
}

std::string
ShaderComposer::_build(const std::string &path, std::unordered_set<std::string> &included_sources)
{
    std::string source = load_file(path);

    std::vector<std::string> included_filepaths = parse_includes(source);

    if (included_filepaths.empty())
    {
        return source;
    }

    for (auto &include_path : included_filepaths)
    {
        if (included_sources.contains(include_path))
        {
            replace_include(source, include_path, "");
            continue;
        }

        source_names.push_back(include_path);
        included_sources.insert(include_path);

        std::string include_contents = std::format("#line 0 {}\n", source_names.size() - 1);
        include_contents += _build(include_path, included_sources);

        replace_include(source, include_path, include_contents);
    }

    return source;
}

} // namespace engine::shader
