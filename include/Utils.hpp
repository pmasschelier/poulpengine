#pragma once

#include <iterator>
#include <filesystem>
#include <memory>
#include <numeric>
#include <optional>

#include <GL/glew.h>

namespace plp
{

template <typename T>
using Opt = std::optional<std::shared_ptr<T>>;

std::optional<std::string> readFile(std::filesystem::path const &path);

} // namespace plp
