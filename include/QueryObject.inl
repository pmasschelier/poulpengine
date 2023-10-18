namespace plp
{

template<QueryType T>
QueryObject<T>::QueryObject(/* args */)
{
	glCreateQueries(T, 1, &id);
}

template<QueryType T>
QueryObject<T>::~QueryObject()
{
	glDeleteQueries(1, &id);
}

template<QueryType T>
GLint QueryObject<T>::querySync(std::function<void()> drawAction, GLuint index) const
{
	glBeginQueryIndexed(T, index, id);
	drawAction();
	glEndQueryIndexed(T, index);
	GLint result{};
	glGetQueryObjectiv(id, GL_QUERY_RESULT, &result);
	return result;
}


	
} // namespace plp
