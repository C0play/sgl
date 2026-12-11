#pragma once

#include <string>
#include <unordered_set>
#include <vector>

namespace engine::shader
{
class Define
{
  public:
    Define(const std::string &name, int value);
    Define(const std::string &name, float value);
    Define(const std::string &name);

    std::string to_string() const;

  private:
    std::string name;
    std::string value;
};

struct Config {
    std::string path;
    std::vector<shader::Define> defines = {};
    unsigned int version = 460;
};

class Composer
{
  public:
    std::string build(const Config &config);
    std::string get_name(unsigned int id) const;

  private:
    std::vector<std::string> source_names;

    std::string _build(
        const std::string &path,
        std::unordered_set<std::string> &included_sources,
        std::unordered_set<std::string> &active_sources
    );
};
} // namespace engine::shader
