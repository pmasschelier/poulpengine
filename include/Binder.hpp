#ifndef BINDER_HPP
#define BINDER_HPP

#include <memory>
#include <GL/glew.h>

namespace plp
{

class Binder;

class Bindable
{	
	friend Binder;
private:
	virtual GLuint bind(bool save = false) const = 0;
	virtual void unbind(GLuint resetValue = 0) const = 0;

public:
	virtual ~Bindable() = default;
};


class Binder
{
private:

	Bindable const& obj;
	GLuint resetValue = 0;

public:

	Binder(Bindable const& obj, bool save = false) : obj(obj)
	{
		resetValue = obj.bind(save);
	}

	~Binder()
	{
		obj.unbind(resetValue);
	}

	Binder(const Binder&) = delete;
	Binder& operator=(const Binder&) = delete;
};

} // namespace plp


#endif