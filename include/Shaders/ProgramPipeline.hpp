#ifndef PROGRAMPIPELINE_HPP
#define PROGRAMPIPELINE_HPP

#include "Shaders/ShaderProgram.hpp"
#include "../Binder.hpp"
#include <unordered_map>

namespace plp
{

class ProgramPipeline : public Bindable
{

public:

	ProgramPipeline();

	~ProgramPipeline();

	bool useProgram(std::shared_ptr<ShaderProgram> const& program);

	bool useProgramStages(std::shared_ptr<ShaderProgram> const& program, GLbitfield stages);

	void removeProgram(std::shared_ptr<ShaderProgram> const& program);

	GLuint getId() const;

private:

	GLuint bind(bool save = false) const;

	void unbind(GLuint resetValue = 0) const;

	GLuint m_id;

	std::array<std::shared_ptr<ShaderProgram>, 5> m_stages;

};

} // namespace plp


#endif