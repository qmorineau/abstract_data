#ifndef LIST_HPP
#define LIST_HPP

#include <memory>

#include "algorithm.hpp"
#include "functional.hpp"
#include "cstddef.hpp"
#include "type_traits.hpp"
#include "guards.hpp"
#include "list_node.hpp"
#include "list_iterator.hpp"

namespace ft
{
	template <class T, class Allocator = std::allocator<T> >
	class list
	{
		public:
			// types:
			typedef typename Allocator::reference					reference;
			typedef typename Allocator::const_reference				const_reference;
			typedef typename Allocator::pointer						pointer;
			typedef typename Allocator::const_pointer				const_pointer;
			typedef T												value_type;
			typedef size_t											size_type;
			typedef ptrdiff_t										difference_type;
			typedef Allocator										allocator_type;
			typedef detail::list_iterator<T>						iterator;
			typedef detail::list_iterator<T, const T*, const T&>	const_iterator;
			typedef ft::reverse_iterator<iterator>					reverse_iterator;
			typedef ft::reverse_iterator<const_iterator>			const_reverse_iterator;
			// construct/copy/destroy:
			explicit list(const Allocator& = Allocator());
			explicit list(size_type n, const T& value = T(), const Allocator& = Allocator());
			template <class InputIterator>
			list(InputIterator first, InputIterator last, const Allocator& = Allocator(), typename enable_if<!is_integral<InputIterator>::value>::type* = 0);
			list(const list<T,Allocator>& x);
			~list();
			list<T,Allocator>& operator=(const list<T,Allocator>& x);
			template <class InputIterator>
			void assign(InputIterator first, InputIterator last, typename enable_if<!is_integral<InputIterator>::value>::type* = 0);
			void assign(size_type n, const T& t);
			allocator_type get_allocator() const;
			// iterators:
			iterator begin();
			const_iterator begin() const;
			iterator end();
			const_iterator end() const;
			reverse_iterator rbegin();
			const_reverse_iterator rbegin() const;
			reverse_iterator rend();
			const_reverse_iterator rend() const;
			// capacity:
			bool empty() const;
			size_type size() const;
			size_type max_size() const;
			void resize(size_type sz, T c = T());
			// element access:
			reference front();
			const_reference front() const;
			reference back();
			const_reference back() const;
			// modifiers:
			void push_front(const T& x);
			void pop_front();
			void push_back(const T& x);
			void pop_back();
			iterator insert(iterator position, const T& x);
			void insert(iterator position, size_type n, const T& x);
			template <class InputIterator>
			void insert(iterator position, InputIterator first, InputIterator last, typename enable_if<!is_integral<InputIterator>::value>::type* = 0);
			iterator erase(iterator position);
			iterator erase(iterator position, iterator last);
			void swap(list<T,Allocator>&);
			void clear();
			// list operations:
			void splice(iterator position, list<T,Allocator>& x);
			void splice(iterator position, list<T,Allocator>& x, iterator it);
			void splice(iterator position, list<T,Allocator>& x, iterator first, iterator last);
			void remove(const T& value);
			template <class Predicate>
			void remove_if(Predicate pred);
			void unique();
			template <class BinaryPredicate>
			void unique(BinaryPredicate binary_pred);
			void merge(list<T,Allocator>& x);
			template <class Compare>
			void merge(list<T,Allocator>& x, Compare comp);
			void sort();
			template <class Compare>
			void sort(Compare comp);
			void reverse();
		private:
			typedef detail::list_node_base<T>								node_type;
			typedef node_type*												node_pointer;
			typedef detail::list_node_value<T>								node_value;
			typedef node_value*												node_value_pointer;		
			typedef typename Allocator::template rebind<node_value>::other	node_allocator;

			allocator_type	_allocator;
			node_allocator	_node_alloc;
			node_type		_sentinel;
			size_type		_size;

			void init_sentinel();
			template <class Compare>
			static void merge_sort(list<T,Allocator>& l, Compare comp);
	};
	// non-members
	template <class T, class Allocator>
	bool operator==(const list<T,Allocator>& x, const list<T,Allocator>& y);
	template <class T, class Allocator>
	bool operator< (const list<T,Allocator>& x, const list<T,Allocator>& y);
	template <class T, class Allocator>
	bool operator!=(const list<T,Allocator>& x, const list<T,Allocator>& y);
	template <class T, class Allocator>
	bool operator> (const list<T,Allocator>& x, const list<T,Allocator>& y);
	template <class T, class Allocator>
	bool operator>=(const list<T,Allocator>& x, const list<T,Allocator>& y);
	template <class T, class Allocator>
	bool operator<=(const list<T,Allocator>& x, const list<T,Allocator>& y);
	// specialized algorithms:
	template <class T, class Allocator>
	void swap(list<T,Allocator>& x, list<T,Allocator>& y);			
}

#include "list.tpp"

#endif