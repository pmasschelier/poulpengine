#ifndef DRAWINDIRECTCOMMAND_HPP
#define DRAWINDIRECTCOMMAND_HPP

#include <cstdint>

namespace plp
{

struct DrawArraysIndirectCommand
{
	std::uint32_t count;
	std::uint32_t instanceCount = 1;
	std::uint32_t first = 0;
	std::uint32_t baseInstance = 0;
};

struct DrawElementsIndirectCommand
{
	std::uint32_t count;
	std::uint32_t instanceCount = 1;
	std::uint32_t firstIndex = 0;
	std::uint32_t baseVertex = 0;
	std::uint32_t baseInstance = 0;
};

union DrawIndirectCommand {
	DrawArraysIndirectCommand command;
	DrawElementsIndirectCommand indexedCommand;
};

} // namespace plp

#endif