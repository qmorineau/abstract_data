#ifndef RBTREE_NODE_HPP
#define RBTREE_NODE_HPP

namespace ft
{
	namespace detail
	{
		enum node_color
		{
			RED,
			BLACK
		};

		template <typename T>
		struct rbtree_node_value;

		template <typename T>
		struct rbtree_node_base
		{
			node_color				color;
			rbtree_node_value<T>*	left;
			rbtree_node_value<T>*	right;
			rbtree_node_value<T>*	parent;

			rbtree_node_base(node_color c = RED) :
				color(c),
				left(0),
				right(0),
				parent(0)
			{}
		};

		template <typename T>
		struct rbtree_node_value : public rbtree_node_base<T>
		{
			T	value;

			rbtree_node_value(node_color c = RED, T v = 0) :
				rbtree_node_base<T>(c),
				value(v)
			{}
		};
	}
}

#endif