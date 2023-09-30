#include "Shaders/ProgramPipeline.hpp"

#include <iostream>

namespace plp {

ProgramPipeline::ProgramPipeline()
{
	glCreateProgramPipelines(1, &m_id);
}

ProgramPipeline::~ProgramPipeline()
{
	glDeleteProgramPipelines(1, &m_id);
}

bool ProgramPipeline::useProgram(std::shared_ptr<ShaderProgram> const& program)
{
	GLbitfield stages = program->m_types;
	return useProgramStages(program, stages);
}

bool ProgramPipeline::useProgramStages(std::shared_ptr<ShaderProgram> const& program, GLbitfield stages)
{
	if(program) {
		[[unlikely]]
		if(!program->linkedSuccessfully()) {
			std::cerr << "Attempt to use a program which was not linked successfuly in a shader pipeline." << std::endl;
			return false;
		}
		[[unlikely]]
		if(!program->isSeparable()) {
			std::cerr << "Attempt to use a program which is not separable in a shader pipeline." << std::endl;
			return false;
		}

		for(unsigned i = 0; i < m_stages.size(); i++) {
			if(stages & (1 << i))
				m_stages[i] = program;
		}
	}
	
	glUseProgramStages(m_id, stages, program ? program->getID() : 0);
	return true;
}

void ProgramPipeline::removeProgram(std::shared_ptr<ShaderProgram> const& program)
{
	GLbitfield stages{};
	for(unsigned i = 0; i < m_stages.size(); i++) {
		if(m_stages[i] == program) {
			m_stages[i] = nullptr;
			stages |= 1 << i;
		}
	}

	glUseProgramStages(m_id, stages, 0);
}

GLuint ProgramPipeline::getId() const {
	return m_id;
}

GLuint ProgramPipeline::bind(bool save) const {
	GLint current{};
	if(save)
		glGetIntegerv(GL_PROGRAM_PIPELINE_BINDING, &current);
	glBindProgramPipeline(m_id);
	return current;
}

void ProgramPipeline::unbind(GLuint resetValue) const {
	glBindProgramPipeline(resetValue);
}

} // namespace plp