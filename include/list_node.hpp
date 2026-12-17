#ifndef LIST_NODE_HPP
#define LIST_NODE_HPP

namespace ft
{
	namespace detail
	{
		template <typename T>
		struct list_node_base
		{
			list_node_base	*next;
			list_node_base	*prev;

			list_node_base() : 
				next(0),
				prev(0)
			{}
		};

		template <typename T>
		struct list_node_value : public list_node_base<T>
		{
			T				value;
			list_node_value(T v = 0) :
				list_node_base<T>(),
				value(v)
			{}
		};

		template <typename T>
		static list_node_value<T>& to_node_value(list_node_base<T>& n)
		{
			return static_cast<list_node_value<T>&>(n);
		}
	}
}

#endif