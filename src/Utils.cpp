#include "Utils.hpp"

#include <expected>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <new>
#include <string_view>

namespace plp
{

std::expected<std::string, std::string_view> readFile(std::filesystem::path const &path)
{
	if (!std::filesystem::exists(path))
		return std::unexpected("File does not exist");
	if (!std::filesystem::is_regular_file(path))
		return std::unexpected("File is not a regular file");

	std::ifstream file(path, std::ios::in);
	if (file.fail())
		return std::unexpected("Failed to open file");

	std::string content;
	file.seekg(0, std::ios::end);
	if (file.fail())
		return std::unexpected("Failed to seek end of file");
	const auto length = file.tellg();
	if (length == -1)
		return std::unexpected("Failed to get file size");
	else if (length == 0)
		return content;
	file.seekg(0, std::ios::beg);

	try
	{
		content.resize(length);
	}
	catch (const std::length_error &e)
	{
		return std::unexpected("File too large to be read");
	}
	catch (const std::bad_alloc &e)
	{
		return std::unexpected("Failed to allocate memory for file content");
	}

	file.read(content.data(), static_cast<std::ptrdiff_t>(content.size()));
	if (file.fail())
		return std::unexpected("Failed to read file content");

	return content;
}

} // namespace plp
