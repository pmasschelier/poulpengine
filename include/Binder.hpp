#ifndef BINDER_HPP
#define BINDER_HPP

#include <functional>

namespace plp
{

class Bindable
{

public:

	virtual ~Bindable() = default;

	virtual void bind(std::function<void()> const& action, bool save = false) const = 0;

};


/* class Binder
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
}; */

} // namespace plp


#endif