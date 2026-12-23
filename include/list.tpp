#ifndef LIST_TPP
#define LIST_TPP

namespace ft
{
	// ======================
	//	Construct / Destruct
	// ======================

	template <class T, class Allocator>
	list<T, Allocator>::list(const Allocator& alloc)
		: _allocator(alloc), _node_alloc(alloc), _size(0)
	{
		// Complexity: O(1)
		init_sentinel();
	}

	template <class T, class Allocator>
	list<T, Allocator>::list(size_type n, const T& value, const Allocator& alloc)
		: _allocator(alloc), _node_alloc(alloc), _size(0)
	{
		// Complexity: O(n)
		init_sentinel();
		try
		{
			insert(end(), n, value);		
		}
		catch(...)
		{
			clear();
			throw;
		}
	}
	
	template <class T, class Allocator>
	template <class InputIterator>
	list<T, Allocator>::list(InputIterator first, InputIterator last, const Allocator& alloc, typename enable_if<!is_integral<InputIterator>::value>::type*)
		: _allocator(alloc), _node_alloc(alloc), _size(0)
	{
		// Complexity: O(distance(first, last))
		init_sentinel();
		try
		{
			while (first != last)
			{
				push_back(*first);
				++first;
			}
		}
		catch(...)
		{
			clear();
			throw ;
		}
	}

	template <class T, class Allocator>
	list<T, Allocator>::list(const list<T,Allocator>& x) : _allocator(x._allocator), _node_alloc(x._node_alloc), _size(0)
	{
		// Complexity: O(x.size())
		init_sentinel();
		try
		{
			for (const_iterator it = x.begin(); it != x.end(); ++it)
				push_back(*it);
		}
		catch(...)
		{
			clear();
			throw ;
		}
	}

	template <class T, class Allocator>
	list<T, Allocator>::~list()
	{
		// Complexity: O(size())
		clear();
	}

	// =====================
	//	    Assignement
	// =====================

	template <class T, class Allocator>
	list<T,Allocator>&
	list<T, Allocator>::operator=(const list<T,Allocator>& x)
	{
		/*
			Complexity:
			this: O(size())
			x: O(x.size())
		*/
		if (this != &x)
			assign(x.begin(), x.end());
		return *this;
	}

	template <class T, class Allocator>
	template <class InputIterator>
	void
	list<T, Allocator>::assign(InputIterator first, InputIterator last, typename enable_if<!is_integral<InputIterator>::value>::type*)
	{
		// Complexity: O(distance(first, last))
		iterator it = begin();

		while (it != end() && first != last)
		{
			*it = *first;
			++it;
			++first;
		}

		if (first == last)
			erase(it, end());
		else
			insert(end(), first, last);
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::assign(size_type n, const T& t)
	{
		// Complexity: O(n)
		iterator it = begin();

		for (;it != end() && n > 0; ++it, --n)
			*it = t;
		if (n == 0)
			erase(it, end());
		else
			insert(end(), n, t);
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::allocator_type
	list<T, Allocator>::get_allocator() const
	{
		// Complexity: O(1)
		return _allocator;
	}

	// =====================
	//	     Iterators
	// =====================
	
	template <class T, class Allocator>
	typename list<T, Allocator>::iterator
	list<T, Allocator>::begin()
	{
		// Complexity: O(1)
		return iterator(_sentinel.next);
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::const_iterator
	list<T, Allocator>::begin() const
	{
		// Complexity: O(1)
		return const_iterator(_sentinel.next);
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::iterator
	list<T, Allocator>::end()
	{
		// Complexity: O(1)
		return iterator(&_sentinel);
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::const_iterator
	list<T, Allocator>::end() const
	{
		// Complexity: O(1)
		return const_iterator(const_cast<node_pointer>(&_sentinel));
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::reverse_iterator
	list<T, Allocator>::rbegin()
	{
		// Complexity: O(1)
		return reverse_iterator(end());
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::const_reverse_iterator
	list<T, Allocator>::rbegin() const
	{
		// Complexity: O(1)
		return const_reverse_iterator(end());
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::reverse_iterator
	list<T, Allocator>::rend()
	{
		// Complexity: O(1)
		return reverse_iterator(begin());
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::const_reverse_iterator
	list<T, Allocator>::rend() const
	{
		// Complexity: O(1)
		return const_reverse_iterator(begin());
	}

	// ====================
	//	     Capacity
	// ====================

	template <class T, class Allocator>
	bool
	list<T, Allocator>::empty() const
	{
		// Complexity: O(1)
		return _size == 0;
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::size_type
	list<T, Allocator>::size() const
	{
		// Complexity: O(1) or O(size())
		return _size;
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::size_type
	list<T, Allocator>::max_size() const
	{
		// Complexity: O(1)
		return _node_alloc.max_size();
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::resize(size_type sz, T c)
	{
		// Complexity: O(size() - sz)
		if (sz < _size)
		{
			while (sz < _size)
				pop_back();
		}
		else
		{
			while (_size < sz)
				insert(end(), c);
		}
	}

	// ======================
	//	   Element Access
	// ======================

	template <class T, class Allocator>
	typename list<T, Allocator>::reference
	list<T, Allocator>::front()
	{
		// Complexity: O(1)
		return *begin();
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::const_reference
	list<T, Allocator>::front() const
	{
		// Complexity: O(1)
		return *begin();
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::reference
	list<T, Allocator>::back()
	{
		// Complexity: O(1)
		return *(--end());
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::const_reference
	list<T, Allocator>::back() const
	{
		// Complexity: O(1)
		return *(--end());
	}

	// =====================
	//	     Modifiers
	// =====================

	template <class T, class Allocator>
	void
	list<T, Allocator>::push_front(const T& x)
	{
		// Complexity: O(1)
		insert(begin(), x);
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::pop_front()
	{
		// Complexity: O(1)
		erase(begin());
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::push_back(const T& x)
	{
		// Complexity: O(1)
		insert(end(), x);
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::pop_back()
	{
		// Complexity: O(1)
		erase(--end());
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::iterator
	list<T, Allocator>::insert(iterator position, const T& x)
	{
		// Complexity: O(1)
		node_pointer prev = position.base()->prev;
		node_pointer next = position.base();
		node_value_pointer new_node = _node_alloc.allocate(1);
		detail::MemoryGuard<node_value, node_allocator> guard(_node_alloc);
		guard.push(new_node, 1);
		_allocator.construct(&new_node->value, x);
		guard.release();
		new_node->prev = prev;
		new_node->next = next;
		next->prev = new_node;
		prev->next = new_node;
		++_size;
		return iterator(new_node);
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::insert(iterator position, size_type n, const T& x)
	{
		// Complexity: O(n)
		for (size_type i = 0; i < n; ++i)
			insert(position, x);
	}

	template <class T, class Allocator>
	template <class InputIterator>
	void
	list<T, Allocator>::insert(iterator position, InputIterator first, InputIterator last, typename enable_if<!is_integral<InputIterator>::value>::type*)
	{
		// Complexity: O(distance(first, last))
		while (first != last)
		{
			insert(position, *first);
			++first;
		}
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::iterator
	list<T, Allocator>::erase(iterator position)
	{
		// Complexity: O(1)
		node_pointer base = position.base();
		node_value& to_destroy = detail::to_node_value(*base);
		iterator ret = iterator(to_destroy.next);
		to_destroy.next->prev = to_destroy.prev;
		to_destroy.prev->next = to_destroy.next;
		_allocator.destroy(&to_destroy.value);
		_node_alloc.deallocate(&to_destroy, 1);
		--_size;
		return ret;
	}

	template <class T, class Allocator>
	typename list<T, Allocator>::iterator
	list<T, Allocator>::erase(iterator position, iterator last)
	{
		// Complexity: O(distance(pos, last))
		while (position != last)
			erase(position++);
		return last;
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::swap(list<T,Allocator>& other)
	{
		// Complexity: O(1)
		ft::swap(_allocator, other._allocator);
		ft::swap(_node_alloc, other._node_alloc);
		ft::swap(_size, other._size);

		ft::swap(_sentinel.prev, other._sentinel.prev);
		ft::swap(_sentinel.next, other._sentinel.next);

		if (_size == 0)
		{
			_sentinel.prev = &_sentinel;
			_sentinel.next = &_sentinel;
		}
		else
		{
			_sentinel.prev->next = &_sentinel;
			_sentinel.next->prev = &_sentinel;
		}
		if (other._size == 0)
		{
			other._sentinel.prev = &other._sentinel;
			other._sentinel.next = &other._sentinel;
		}
		else
		{
			other._sentinel.prev->next = &other._sentinel;
			other._sentinel.next->prev = &other._sentinel;
		}
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::clear()
	{
		// Complexity: O(size())
		iterator it = begin();
		while (it != end())
		{
			node_pointer base = (it++).base();
			node_value& to_destroy = detail::to_node_value(*base);
			_allocator.destroy(&to_destroy.value);
			_node_alloc.deallocate(&to_destroy, 1);
			--_size;
		}
		_sentinel.prev = &_sentinel;
		_sentinel.next = &_sentinel;
	}

	// =====================
	//	  List Operation
	// =====================

	template <class T, class Allocator>
	void
	list<T, Allocator>::splice(iterator position, list<T,Allocator>& x)
	{
		// Complexity: O(1)
		if (x.empty())
			return ;
		splice(position, x, x.begin(), x.end());
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::splice(iterator position, list<T,Allocator>& x, iterator it)
	{
		// Complexity: O(1) 
		if (position == it)
			return ;
		node_pointer to_insert = it.base();
		to_insert->prev->next = to_insert->next;
		to_insert->next->prev = to_insert->prev;
		node_pointer pos = position.base();
		to_insert->prev = pos->prev;
		to_insert->next = pos;
		to_insert->prev->next = to_insert;
		to_insert->next->prev = to_insert;
		--x._size;
		++_size;
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::splice(iterator position, list<T,Allocator>& x, iterator first, iterator last)
	{
		/*
			Complexity:
				x == *this: O(1)
				else: O(distance(first, last))
		*/
		if (first == last)
			return ;
		size_type n;
		if (this != &x)
			n = ft::distance(first, last);
		node_pointer first_node = first.base();
		node_pointer last_node = last.base()->prev;
		node_pointer pos = position.base();

		first_node->prev->next = last.base();
		last.base()->prev = first_node->prev;

		first_node->prev = pos->prev;
		last_node->next = pos;
		pos->prev->next = first_node;
		pos->prev = last_node;

		if (this != &x)
		{
			x._size -= n;
			_size += n;
		}
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::remove(const T& value)
	{
		// Complexity: comparaison: O(distance(begin(), end()) 
		list<T, Allocator> to_remove;
		iterator it = begin();
		while (it != end())
		{
			iterator next = it;
			++next;
			if (*it == value)
				to_remove.splice(to_remove.end(), *this, it);
			it = next;
		}
	}

	template <class T, class Allocator>
	template <class Predicate>
	void
	list<T, Allocator>::remove_if(Predicate pred)
	{
		// Complexity: predicate use: O(distance(begin(), end()) 
		list<T, Allocator> to_remove;
		iterator it = begin();
		while (it != end())
		{
			iterator next = it;
			++next;
			if (pred(*it))
				to_remove.splice(to_remove.end(), *this, it);
			it = next;
		}
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::unique()
	{
		/*
			N = distance(begin(), end())
			Complexity:
				empty: no comparison
				comparaison==: exactly O(N)
		*/
		unique(equal_to<T>());
	}

	template <class T, class Allocator>
	template <class BinaryPredicate>
	void
	list<T, Allocator>::unique(BinaryPredicate binary_pred)
	{
		/*
			N = distance(begin(), end())
			Complexity:
				empty: no comparison
				predicate: exactly O(N)
		*/
		if (empty())
			return ;
		iterator it = begin();
		iterator next = it;
		++next;
		while (next != end())
		{
			if (binary_pred(*it, *next))
				next = erase(next);
			else
				it = next++;
		}
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::merge(list<T,Allocator>& x)
	{
		/*
			Complexicity:
				x == *this: no comparaison
				else: comparison < : at most 0(distance(begin(), end()) + distance(x.begin(), x.end()) - 1)
		*/
		merge(x, less<T>());
	}

	template <class T, class Allocator>
	template <class Compare>
	void
	list<T, Allocator>::merge(list<T,Allocator>& x, Compare comp)
	{
		/*
			Complexicity:
				x == *this: no comparaison
				else: comparison comp: at most 0(distance(begin(), end()) + distance(x.begin(), x.end()) - 1)
		*/
		if (this != &x)
		{
			iterator it = begin();
			while (it != end())
			{
				iterator to_insert = x.begin();
				if (to_insert == x.end())
					return;
				if (comp(*to_insert, *it))
					splice(it, x, to_insert);
				else
					++it;
			}
			splice(end(), x, x.begin(), x.end());
		}
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::sort()
	{
		// Complexity: N = size() 
		//		comparaison: approximately N⋅log(N)
		merge_sort(*this, less<T>());
	}

	template <class T, class Allocator>
	template <class Compare>
	void
	list<T, Allocator>::sort(Compare comp)
	{
		// Complexity: N = size() 
		//		comparaison comp: approximately N⋅log(N)
		merge_sort(*this, comp);
	}

	template <class T, class Allocator>
	void
	list<T, Allocator>::reverse()
	{
		// Complexity: O(size())
		node_pointer current = &_sentinel;
		do
		{
			ft::swap(current->prev, current->next);
			current = current->prev;
		}
		while (current != &_sentinel);
	}

	// =====================
	//	  Private-Members
	// =====================

	template <class T, class Allocator>
	void
	list<T, Allocator>::init_sentinel()
	{
		_sentinel.prev = &_sentinel;
		_sentinel.next = &_sentinel;
	}

	template <class T, class Allocator>
	template <class Compare>
	void
	list<T, Allocator>::merge_sort(list<T,Allocator>& l, Compare comp)
	{
		if (l.size() < 2)
			return ;
		iterator middle = l.begin();
		for (size_type i = 0; i < l.size() / 2; ++i)
			++middle;
		list<T, Allocator> right;
		right.splice(right.begin(), l, middle, l.end());
		merge_sort(l, comp);
		merge_sort(right, comp);
		l.merge(right, comp);
	}

	// =====================
	//	    Non-Members
	// =====================

	template <class T, class Allocator>
	bool
	operator==(const list<T,Allocator>& x, const list<T,Allocator>& y)
	{
		/*
			Complexity:
				x.size() != y.size(): O(1)
				else: O(size())
		*/
		if (x.size() != y.size())
			return false;
		typedef typename list<T,Allocator>::const_iterator const_iterator;
		const_iterator itx = x.begin();
		const_iterator ity = y.begin();
		for (; itx != x.end() && ity != y.end(); ++itx, ++ity)
		{
			if (!(*itx == *ity))
				return false;
		}
		return true;
	}

	template <class T, class Allocator>
	bool
	operator!=(const list<T,Allocator>& x, const list<T,Allocator>& y)
	{
		/*
			Complexity:
				x.size() != y.size(): O(1)
				else: O(size())
		*/
		return !(x == y);
	}

	template <class T, class Allocator>
	bool
	operator< (const list<T,Allocator>& x, const list<T,Allocator>& y)
	{
		// Complexity: O(size())
		return ft::lexicographical_compare(x.begin(), x.end(), y.begin(), y.end());
	}

	template <class T, class Allocator>
	bool
	operator> (const list<T,Allocator>& x, const list<T,Allocator>& y)
	{
		// Complexity: O(size())
		return (y < x);
	}

	template <class T, class Allocator>
	bool
	operator>=(const list<T,Allocator>& x, const list<T,Allocator>& y)
	{
		// Complexity: O(size())
		return !(x < y);
	}

	template <class T, class Allocator>
	bool
	operator<=(const list<T,Allocator>& x, const list<T,Allocator>& y)
	{
		// Complexity: O(size())
		return !(y < x);
	}

	// ======================
	//	  Specialized Algo
	// ======================

	template <class T, class Allocator>
	void
	swap(list<T,Allocator>& x, list<T,Allocator>& y)
	{
		// Complexity: O(1)
		x.swap(y);
	}
}

#endif