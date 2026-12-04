#ifndef RBTREE_HELPERS_HPP
#define RBTREE_HELPERS_HPP

#include "rbtree_node.hpp"

namespace ft
{
	namespace detail
	{
		template <typename T>
		static rbtree_node_base<T>* minimum(rbtree_node_base<T>* n, rbtree_node_base<T>* nil)
		{
			while (n->left != nil)
				n = n->left;
			return n;
		}

		template <typename T>
		static rbtree_node_base<T>* maximum(rbtree_node_base<T>* n, rbtree_node_base<T>* nil)
		{
			while (n->right != nil)
				n = n->right;
			return n;
		}

		template <typename T>
		static rbtree_node_base<T>* prev(rbtree_node_base<T>* n, rbtree_node_base<T>* nil)
		{
			if (n == nil)
				n = n->right;	
			else if (n->left != nil)
			{
				n = n->left;
				while (n->right != nil)
					n = n->right;
			}
			else
			{
				rbtree_node<T>*	old = n;
				n = n->parent;
				while (n && n->left == old)
				{
					old = n;
					n = n->parent;
				}
				if (!n)
					n = nil;
			}
			return n;
		}

		template <typename T>
		static rbtree_node_base<T>* next(rbtree_node_base<T>* n, rbtree_node_base<T>* nil)
		{
			if (n->right != nil)
			{
				n = n->right;
				while (n->left != nil)
					n = n->left;
			}
			else
			{
				rbtree_node<T>*	old = n;
				n = n->parent;
				while (n && n->right == old)
				{
					old = n;
					n = n->parent;
				}
				if (!n)
					n = nil;
			}
			return n;
		}

		template <typename T>
		static rbtree_node_value<T>*	node_value(rbtree_node_base<T>* base)
		{
			return static_cast<rbtree_node_value<T>*>(base);
		}
	}
}
#endif