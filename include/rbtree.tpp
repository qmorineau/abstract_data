#ifndef RBTREE_TPP
#define RBTREE_TPP

namespace ft
{
	namespace detail
	{
		// ======================
		//	Construct / Destruct
		// ======================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rbtree(const Compare& comp, const Allocator& alloc)
			:	_alloc(alloc),
				_node_alloc(alloc),
				_comp(comp),
				_root(0),
				_size(0)
		{
			// Complexity: O(1)
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rbtree(const rbtree& x)
			:	_alloc(x._alloc),
				_node_alloc(x._node_alloc),
				_comp(x._comp),
				_root(0),
				_size(x._size)
		{
			// Complexity: O(x.size())
			try
			{
				_root = clone_subtree(x._root, 0);
				update_header();
			}
			catch(...)
			{
				destroy_all();
				throw;
			}
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::~rbtree()
		{
			// Complexity: O(size());
			destroy_all();
		}

		// =====================
		//	    Assignement
		// =====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>&
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::operator=(const rbtree& x)
		{
			// Complexity: O(size() + x.size());
			if (this != &x)
			{
				clear();
				_root = clone_subtree(x._root, 0);	
				_size = x._size;
				_alloc = x._alloc;
				_node_alloc = x._node_alloc;
				_comp = x._comp;
				_key_of = x._key_of;
				update_header();
			}
			return *this;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::allocator_type
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::get_allocator() const
		{
			// Complexity: O(1);
			return _alloc;
		}

		// =====================
		//	     Iterators
		// =====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::begin()
		{
			// Complexity: O(1)
			return iterator(_header.left, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::begin() const
		{
			// Complexity: O(1)
			return const_iterator(_header.left, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::end()
		{
			// Complexity: O(1)
			return iterator(0, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_iterator	
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::end() const
		{
			// Complexity: O(1)
			return const_iterator(0, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::reverse_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rbegin()
		{
			// Complexity: O(1)
			return reverse_iterator(end());
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_reverse_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rbegin() const
		{
			// Complexity: O(1)
			return const_reverse_iterator(end());
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::reverse_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rend()
		{
			// Complexity: O(1)
			return reverse_iterator(begin());
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_reverse_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rend() const
		{
			// Complexity: O(1)
			return const_reverse_iterator(begin());
		}

		// ====================
		//	     Capacity
		// ====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		bool
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::empty() const
		{
			// Complexity: O(1)
			return (_size == 0);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::size_type
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::size() const
		{
			// Complexity: O(1)
			return _size;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::size_type
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::max_size() const
		{
			// Complexity: O(1)
			return ft::min(_alloc.max_size(), _node_alloc.max_size());
		}

		// ====================
		//	  Element Access
		// ====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::reference
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::at(const Key& key)
		{
			// Complexity: O(log(size()))
			node_pointer node = search(_root, key);
			if (!node)
				throw ft::out_of_range("rbtree::at");
			return node->value;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_reference
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::at(const Key& key) const
		{
			// Complexity: O(log(size()))
			node_pointer node = search(_root, key);
			if (!node)
				throw ft::out_of_range("rbtree::at");
			return node->value;
		}

		// =====================
		//	     Modifiers
		// =====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		pair<typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator, bool>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::insert_unique(const T& value)
		{
			// Complexity: O(log(size()));
			const Key& key = _key_of(value);
			node_pointer curr = _root;
			node_pointer parent = 0;
			bool go_left = false;

			// searching insert position
			while (curr)
			{
				parent = curr;
				if (_comp(key, _key_of(curr->value)))
				{
					go_left = true;
					curr = curr->left;
				}
				else if (_comp(_key_of(curr->value), key))
				{
					go_left = false;
					curr = curr->right;
				}
				else
					return ft::make_pair(iterator(curr, &_header), false);
			}
			// insertion
			node_pointer node = new_node(value);
			node->parent = parent;
			if (!parent)
				_root = node;
			else if (go_left)
				parent->left = node;
			else
				parent->right = node;
			++_size;
			fix_insert(node);
			update_header(node);
			return ft::make_pair(iterator(node, &_header), true);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		pair<typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator, bool>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::insert_multi(const T& value)
		{
			// Complexity: O(log(size()));
			const Key& key = _key_of(value);
			node_pointer node = new_node(value);
			node_pointer curr = _root;
			node_pointer parent = 0;

			// searching insert position
			while (curr)
			{
				parent = curr;
				if (_comp(key, _key_of(curr->value)))
					curr = curr->left;
				else
					curr = curr->right;
			}
			// insertion
			node->parent = parent;
			if (!parent)
				_root = node;
			else if (_comp(key, _key_of(parent->value)))
				parent->left = node;
			else
				parent->right = node;
			++_size;
			fix_insert(node);
			update_header();
			return pair<iterator, bool>(iterator(node, &_header), true);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::insert_unique(iterator pos, const T& value)
		{
			/*
			Complexity: 
				insertion in position:	amortized O(1)
				else:					O(log(size()))
			*/
			if (!_root)
				return insert_unique(value).first;

			const Key& key = _key_of(value);
			node_pointer hint = pos.base();
			node_pointer before = prev(hint, &_header);
			node_pointer parent = 0;
			bool go_left;

			if (!before)
			{
				if (!_comp(key, _key_of(hint->value)))
					return insert_unique(value).first;
				parent = hint;
				go_left = true;
			}
			else
			{
				if (!_comp(_key_of(before->value), key) || (hint && !_comp(key, _key_of(hint->value))))
					return insert_unique(value).first;
				if (!before->right)
				{
					parent = before;
					go_left = false;
				}
				else
				{
					parent = hint;
					go_left = true;
				}
			}
			node_pointer node = new_node(value);
			node->parent = parent;
			if (go_left)
				parent->left = node;
			else
				parent->right = node;
			++_size;
			fix_insert(node);
			update_header(node);
			return iterator(node, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::insert_multi(iterator pos, const T& value)
		{
			/*
			Complexity: 
				insertion in position:	amortized O(1)
				else:					O(log(size()))
			*/
			if (!_root)
				return insert_unique(value).first;

			const Key& key = _key_of(value);
			node_pointer	hint = pos.base();
			node_pointer	before = prev(hint, &_header);
			node_pointer	parent;
			bool			go_left;

			if (!before)
			{
				if (!_comp(key, _key_of(hint->value)))
					return insert_multi(value).first;
				parent = hint;
				go_left = true;
			}
			else
			{
				if (!_comp(_key_of(before->value), key) || (hint && !_comp(key, _key_of(hint->value))))
					return insert_multi(value).first;
				if (!before->right)
				{
					parent = before;
					go_left = false;
				}
				else
				{
					parent = hint;
					go_left = true;
				}
			}
			node_pointer node = new_node(value);
			node->parent = parent;
			if (go_left)
				parent->left = node;
			else
				parent->right = node;
			++_size;
			fix_insert(node);
			update_header();
			return iterator(node, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::erase(iterator position)
		{
			// Complexity: amortized O(1)
			node_pointer ptr = position.base();
			delete_data(ptr);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::size_type
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::erase(const Key& x)
		{
			// Complexity: O(log(size()) + count(x))
			size_type removed_nodes = 0;
			while (true)
			{
				node_pointer to_delete = search(_root, x);
				if (!to_delete)
					return removed_nodes;
				delete_data(to_delete);
				++removed_nodes;
			}
			return removed_nodes;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::erase(iterator first, iterator last)
		{
			// Complexity: O(log(size()) + distance(first, last))
			while (first != last)
			{
				node_pointer ptr = first.base();
				++first;
				delete_data(ptr);
			}
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::swap(rbtree& other)
		{
			// Complexity: O(1);
			if (this != &other)
			{
				ft::swap(_alloc, other._alloc);
				ft::swap(_node_alloc, other._node_alloc);
				ft::swap(_comp, other._comp);
				ft::swap(_key_of, other._key_of);

				ft::swap(_root, other._root);
				ft::swap(_header.left, other._header.left);
				ft::swap(_header.right, other._header.right);
				ft::swap(_header.parent, other._header.parent);
				ft::swap(_size, other._size);
			}
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::clear()
		{
			// Complexity: O(size());
			clear_sub_tree(_root);
			_root = 0;
			_header.left = _root;
			_header.right = _root;
		}

		// =====================
		//	    Observers
		// =====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		Compare
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::key_comp() const
		{
			// Complexity: O(1);
			return _comp;
		}

		// =====================
		//	    Operations
		// =====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::find(const Key& x)
		{
			// Complexity: O(log(size()))
			return iterator(search(_root, x), &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::find(const Key& x) const
		{
			// Complexity: O(log(size()))
			return const_iterator(search(_root, x), &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::size_type
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::count(const Key& x) const
		{
			// Complexity: O(log(size()) + element found)
			pair<const_iterator, const_iterator> range = equal_range(x);
			size_type count = 0;
			while (range->first != range->second)
			{
				++count;
				++range->first;
			}
			return count;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::lower_bound(const Key& x)
		{
			// Complexity: O(log(size()))
			node_pointer curr = _root;
			node_pointer res = 0;
			while (true)
			{
				if (!curr)
					break;
				if (!_comp(_key_of(curr->value), x))
				{
					res = curr;
					curr = curr->left;
				}
				else
					curr = curr->right;
			}
			return iterator(res, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::lower_bound(const Key& x) const
		{
			// Complexity: O(log(size()))
			node_pointer curr = _root;
			node_pointer res = 0;
			while (true)
			{
				if (!curr)
					break;
				if (!_comp(_key_of(curr->value), x))
				{
					res = curr;
					curr = curr->left;
				}
				else
					curr = curr->right;
			}
			return const_iterator(res, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::upper_bound(const Key& x)
		{
			// Complexity: O(log(size()))
			node_pointer curr = _root;
			node_pointer res = 0;
			while (true)
			{
				if (!curr)
					break;
				if (_comp(x, _key_of(curr->value)))
				{
					res = curr;
					curr = curr->left;
				}
				else
					curr = curr->right;
			}
			return iterator(res, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_iterator
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::upper_bound(const Key& x) const
		{
			// Complexity: O(log(size()))
			node_pointer curr = _root;
			node_pointer res = 0;
			while (true)
			{
				if (!curr)
					break;
				if (_comp(x, _key_of(curr->value)))
				{
					res = curr;
					curr = curr->left;
				}
				else
					curr = curr->right;
			}
			return const_iterator(res, &_header);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		pair<typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator,
			typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::iterator>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::equal_range(const Key& x)
		{
			// Complexity: O(log(size()))
			return ft::make_pair(lower_bound(x), upper_bound(x));
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		pair<typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_iterator,
			typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::const_iterator>
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::equal_range(const Key& x) const
		{
			// Complexity: O(log(size()))
			return ft::make_pair(lower_bound(x), upper_bound(x));
		}

		// =====================
		//	  Private-Members
		// =====================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rotate_left(node_pointer x)
		{
			node_pointer y = x->right;
			x->right = y->left;
			if (y->left)
				y->left->parent = x;
			y->parent = x->parent;
			if (!x->parent)
				_root = y;
			else if (x == x->parent->left)
				x->parent->left = y;
			else
				x->parent->right = y;
			y->left = x;
			x->parent = y;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void 
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::rotate_right(node_pointer y)
		{
			node_pointer x = y->left;
			y->left = x->right;
			if (x->right)
				x->right->parent = y;
			x->parent = y->parent;
			if (!y->parent)
				_root = x;
			else if (y == y->parent->right)
				y->parent->right = x;
			else
				y->parent->left = x;
			x->right = y;
			y->parent = x;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::fix_insert(node_pointer z)
		{
			// Case: Parent is red, needing adjustment
			while (z->parent && z->parent->color == RED)
			{
				node_pointer y = 0;
				if (z->parent == z->parent->parent->left)
				{
					y = z->parent->parent->right; // uncle node
					if (y && y->color == RED)
					{
						// Case 2: both parent and uncle are red
						z->parent->color = BLACK;
						y->color = BLACK;
						z->parent->parent->color = RED;
						z = z->parent->parent; //recursion upward
					}
					else
					{
						// Case 3: parent is red, uncle is black, and z is a right child
						if (z == z->parent->right)
						{
							z = z->parent;
							rotate_left(z);
						}
						// Case 3: left rotation done, recolor and rotate
						z->parent->color = BLACK;
						z->parent->parent->color = RED;
						rotate_right(z->parent->parent); // right rotate to fix violation
					}
				}
				else
				{
					// symmetric cases for when z's parent is the right child
					y = z->parent->parent->left;
					if (y && y->color == RED)
					{
						// Case 2: both parent and uncle are red
						z->parent->color = BLACK;
						y->color = BLACK;
						z->parent->parent->color = RED;
						z = z->parent->parent; //recursion upward
					}
					else
					{
						// Case 3: parent is red, uncle is black, and z is a left child
						if (z == z->parent->left)
						{
							z = z->parent;
							rotate_right(z);
						}
						// Case 3: left rotation done, recolor and rotate
						z->parent->color = BLACK;
						z->parent->parent->color = RED;
						rotate_left(z->parent->parent); // right rotate to fix violation
					}
				}
			}
			// Case 1: Root is always black after insertion fix
			_root->color = BLACK;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::transplant(node_pointer u, node_pointer v)
		{
			if (!u->parent)
				_root = v;
			else if (u == u->parent->left)
				u->parent->left = v;
			else
				u->parent->right = v;
			if (v)
				v->parent = u->parent;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::delete_data(node_pointer& z)
		{
			if (!z)
				return ;
			node_pointer x = 0;
			node_pointer y = z;
			node_color y_base_color = y->color;
			if (!z->left)
			{
				x = z->right;
				transplant(z, z->right);
			}
			else if (!z->right)
			{
				x = z->left;
				transplant(z, z->left);
			}
			else
			{
				y = minimum(z->right);
				y_base_color = y->color;
				x = y->right;
				if (y->parent == z)
				{
					if (x)
						x->parent = y;
				}
				else
				{
					transplant(y, y->right);
					y->right = z->right;
					y->right->parent = y;
				}
				transplant(z, y);
				y->left = z->left;
				y->left->parent = y;
				y->color = z->color;
			}
			if (y_base_color == BLACK && x)
				fix_delete(x);
			_alloc.destroy(&z->value);
			_node_alloc.deallocate(z, 1);
			--_size;
			update_header();
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::fix_delete(node_pointer x)
		{
			while (x != _root && x->color == BLACK)
			{
				node_pointer w = 0;
				if (x == x->parent->left)
				{
					w = x->parent->right; // sibling node
					if (w && w->color == RED)
					{
						// Case 1: sibling is red
						w->color = BLACK;
						x->parent->color = RED;
						rotate_left(x->parent);
						w = x->parent->right;
					}
					if (!w)
						break;
					if ((!w->left || w->left->color == BLACK) && (!w->right || w->right->color == BLACK))
					{
						w->color = RED;
						x = x->parent; // Move up the tree
					}
					else
					{
						if (!w->right || w->right->color == BLACK)
						{
							// Case 3: sibling is black, left child is red, right is black
							w->left->color = BLACK;
							w->color = RED;
							rotate_right(w);
							w = x->parent->right;
						}
						// Case 3: Right child of sibling is red
						w->color = x->parent->color;
						x->parent->color = BLACK;
						w->right->color = BLACK;
						rotate_left(x->parent);
						x = _root;
					}
				}
				else
				{
					// symmetric cases for when x is the right child
					w = x->parent->left;
					if (w && w->color == RED)
					{
						// Case 1: sibling is red
						w->color = BLACK;
						x->parent->color = RED;
						rotate_right(x->parent);
						w = x->parent->left;
					}
					if (!w)
						break;
					if ((!w->left || w->left->color == BLACK)
						&& (!w->right || w->right->color == BLACK))
					{
						w->color = RED;
						x = x->parent; // Move up the tree
					}
					else
					{
						if (!w->left || w->left->color == BLACK)
						{
							// Case 3: sibling is black, left child is black, right is red
							w->right->color = BLACK;
							w->color = RED;
							rotate_left(w);
							w = x->parent->left;
						}
						// Case 3: Right child of sibling is red
						w->color = x->parent->color;
						x->parent->color = BLACK;
						w->left->color = BLACK;
						rotate_right(x->parent);
						x = _root;
					}
				}
			}
			x->color = BLACK;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::node_pointer
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::search(node_pointer node, const Key& key) const
		{
			// Complexity: O(log(N))
			if (!node)
				return node;
			if (!_comp(_key_of(node->value), key) && !_comp(key, _key_of(node->value)))
				return node;
			if (_comp(key, _key_of(node->value)))
				return search(node->left, key);
			return search(node->right, key);
		}

		// ======================
		//	      Utils
		// ======================

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::node_pointer
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::clone_subtree(node_pointer src, node_pointer parent)
		{
			// N = number of element in src tree
			// Complexity: O(N)
			if (!src)
				return 0;
			node_pointer node = new_node(src->value);
			node->color = src->color;
			detail::MemoryGuard<node_type, node_allocator> node_guard(_node_alloc);
			node_guard.push(node, sizeof(node_type));
			detail::ConstructGuard<T, Allocator, iterator> construct_guard(_alloc, iterator(node, &_header));
			construct_guard.push();
			node->parent = parent;

			detail::MemoryGuard<node_type, node_allocator> left_guard(_node_alloc);
			node->left = clone_subtree(src->left, node);
			left_guard.push(node->left, sizeof(node_type));

			node->right = clone_subtree(src->right, node);

			left_guard.release();
			construct_guard.release();
			node_guard.release();
			return node;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::destroy_all()
		{
			// Complexity: O(size())
			clear_sub_tree(_root);
			_root = 0;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::clear_sub_tree(node_pointer subtree)
		{
			// Complexity: O(subtree.size())
			if (!subtree || !subtree)
				return ;
			clear_sub_tree(subtree->right);
			clear_sub_tree(subtree->left);
			_alloc.destroy(&subtree->value);
			_node_alloc.deallocate(subtree, 1);
			--_size;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::update_header(node_pointer new_node)
		{
			// Complexity: O(1)
			if (_size == 1)
			{
				_header.left = new_node;
				_header.right = new_node;
				return;
			}
			if (_comp(_key_of(new_node->value), _key_of(_header.left->value)))
				_header.left = new_node;
			if (_comp(_key_of(_header.right->value), _key_of(new_node->value)))
				_header.right = new_node;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		void
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::update_header()
		{
			// Complexity: O(log(N))
			_header.left = minimum(_root);
			_header.right = maximum(_root);
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		typename rbtree<Key,T,KeyOfValue,Compare,Allocator>::node_pointer
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::new_node(const T& value)
		{
			// Complexity: O(1)
			node_pointer tmp = _node_alloc.allocate(1);
			detail::MemoryGuard<node_type, node_allocator> guard(_node_alloc);
			guard.push(tmp, 1);
			tmp->left = 0;
			tmp->right = 0;
			tmp->parent = 0;
			tmp->color = RED;
			_alloc.construct(&tmp->value, value);
			guard.release();
			return tmp;
		}

		template <class Key, class T, class KeyOfValue, class Compare, class Allocator>
		bool
		rbtree<Key,T,KeyOfValue,Compare,Allocator>::is_valid_tree() const
		{
			vector<size_t> black_counts;
			queue<node_pointer> q;
			queue<node_pointer> leafs;
			if (_root)
				q.push(_root);
			else
				return true;
			while (!q.empty())
			{
				node_pointer node = q.front();
				q.pop();
				if (node->left)
					q.push(node->left);
				if (node->right)
					q.push(node->right);
				if (!node->left || !node->right)
					leafs.push(node);
			}
			while (!leafs.empty())
			{
				node_pointer node = leafs.front();
				leafs.pop();
				size_t	black_node_count = 1;
				while (true)
				{
					if (node->parent == 0 || node == _root)
					{
						black_counts.push_back(black_node_count);
						break;
					}
					if (node->color == BLACK)
						++black_node_count;
					if (node->color == RED && node->parent->color == RED)
						return false;
					node = node->parent;
				}
			}
			for (size_t i = 1; i < black_counts.size(); ++i)
			{
				if (black_counts[0] != black_counts[i])
					return false;
			}
			return true;
		}
	}
}

#endif