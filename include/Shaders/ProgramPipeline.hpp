#ifndef PROGRAMPIPELINE_HPP
#define PROGRAMPIPELINE_HPP

#include "Shaders/ShaderProgram.hpp"
#include "../Binder.hpp"

#include <functional>
#include <unordered_map>

#include <iostream>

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

	template<typename T>
	GLbitfield setUniform(GLbitfield stages, const std::string &name, T value) {
		GLbitfield stages_set{};
		foreachStage(stages, [this, name, value, &stages_set](unsigned i) {
			m_stages[i] && m_stages[i]->setUniform(name, value) && (stages_set |= (1 << i)); 
		});
		return stages_set;
	}

	GLuint getId() const;

private:

	void foreachStage(GLbitfield stages, std::function<void(unsigned)> action);

	GLuint bind(bool save = false) const;

	void unbind(GLuint resetValue = 0) const;

	GLuint id;

	std::array<std::shared_ptr<ShaderProgram>, 5> m_stages;

};

} // namespace plp


#endif