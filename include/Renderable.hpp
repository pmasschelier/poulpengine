#ifndef RENDERABLE_HPP
#define RENDERABLE_HPP

#include "DrawIndirectCommand.hpp"
#include "MappedBufferStorage.hpp"
#include "QueryObject.hpp"
#include "RawModel.hpp"
#include "Shaders/AbstractShaderProgram.hpp"

#include <bitset>
#include <cstdint>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <variant>

namespace plp
{

using DrawIndirectCommand = std::variant<DrawArraysIndirectCommand, DrawElementsIndirectCommand>;

class Renderable
{
	
public:

	[[nodiscard]] unsigned int getInstanceCount() const;

	[[nodiscard]] const RawModel &getRawModel() const;

	[[nodiscard]] DrawIndirectCommand createIndirectRenderingCommand() const;

	virtual void render(StaticBufferStorage &command) const;

protected:

	Renderable(RawModel&& rawmodel, std::shared_ptr<AbstractShaderProgram> program);

	Renderable(std::shared_ptr<const RawModel> rawmodel, std::shared_ptr<AbstractShaderProgram> program);

	virtual ~Renderable() = default;

	void setBaseInstance(unsigned int baseInstance);

	void setInstanceCount(unsigned int instanceCount);

	virtual void render() const;

	std::shared_ptr<AbstractShaderProgram> program;
	std::shared_ptr<const RawModel> rawmodel;

private:

	unsigned int instanceCount = 1;
	unsigned int baseInstance = 0;
};

} // namespace plp


#endif