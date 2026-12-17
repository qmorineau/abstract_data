#ifndef RBTREE_HELPERS_HPP
#define RBTREE_HELPERS_HPP

#include "rbtree_node.hpp"

namespace ft
{
	namespace detail
	{
		template <typename T>
		static rbtree_node_value<T>* minimum(rbtree_node_value<T>* n)
		{
			while (n && n->left)
				n = n->left;
			return n;
		}

		template <typename T>
		static rbtree_node_value<T>* maximum(rbtree_node_value<T>* n)
		{
			while (n && n->right)
				n = n->right;
			return n;
		}

		template <typename T>
		static rbtree_node_value<T>* prev(const rbtree_node_value<T>* n, const rbtree_node_base<T>* h)
		{
			rbtree_node_value<T>* ret = 0;
			if (!n)
				ret = h->right;
			else if (n->left)
			{
				ret = n->left;
				while (ret->right)
					ret = ret->right;
			}
			else
			{
				const rbtree_node_value<T>* old = n;
				ret = n->parent;
				while (ret && ret->left == old)
				{
					old = ret;
					ret = ret->parent;
				}
			}
			return ret;
		}

		template <typename T>
		static rbtree_node_value<T>* next(rbtree_node_value<T>* n)
		{
			rbtree_node_value<T>* ret = 0;
			if (n->right)
			{
				ret = n->right;
				while (ret->left)
					ret = ret->left;
			}
			else
			{
				rbtree_node_value<T>* old = n;
				ret = n->parent;
				while (ret && ret->right == old)
				{
					old = ret;
					ret = ret->parent;
				}
			}
			return ret;
		}
	}
}
#endif