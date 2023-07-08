#ifndef MODEL_HPP
#define MODEL_HPP

#include "RawModel.hpp"
#include "SceneNode.hpp"
#include "ShaderProgram.hpp"

namespace plp {

class Model : public SceneNode {

public:

	Model(std::shared_ptr<RawModel> model, std::shared_ptr<ShaderProgram> shader);

	virtual void render() const;

protected:

	std::shared_ptr<RawModel> model;
	std::shared_ptr<ShaderProgram> shader;

};

}

#endif