#pragma once

#include <expected>
#include <filesystem>
#include <memory>
#include <optional>
#include <string_view>
#include <vector>

#define CASE_VALUE(a)                                                                              \
	case a:                                                                                        \
		return #a

namespace plp
{

template <typename T> using Opt = std::optional<std::shared_ptr<T>>;

template <typename T> using Collection = std::vector<std::shared_ptr<T>>;

/**
 * @brief Safe file reading
 * @param path Path to the file to read
 * @return The file content when the read was successful or error message on failure
 */
std::expected<std::string, std::string_view> readFile(std::filesystem::path const &path);

} // namespace plp
