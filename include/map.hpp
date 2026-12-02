#ifndef MAP_HPP
#define MAP_HPP

#include <memory>
#include <iostream>

#include "functional.hpp"
#include "utility.hpp"
#include "rbtree.hpp"

namespace ft
{
	// Map

	template <class Key, class T, class Compare = less<Key>, class Allocator = std::allocator<pair<const Key, T> > >
	class map
	{
		public:
			// types:
			typedef Key					key_type;
			typedef T					mapped_type;
			typedef pair<const Key, T>	value_type;
			typedef Compare				key_compare;
			typedef Allocator			allocator_type;

			typedef typename Allocator::reference		reference;
			typedef typename Allocator::const_reference	const_reference;
			typedef typename Allocator::pointer			pointer;
			typedef typename Allocator::const_pointer	const_pointer;

			class value_compare : public binary_function<value_type,value_type,bool>
			{
				friend class map;
				protected:
					Compare comp;
					value_compare(Compare c) : comp(c) {}
				public:
					bool operator()(const value_type& x, const value_type& y) const
					{
						return comp(x.first, y.first);
					}
			};
		private:
			typedef detail::rbtree<Key,
				pair<const Key,T>,
				detail::select_first<pair<const Key, T> >,
				Compare,
				Allocator>									tree;
		public:
			// types:
			typedef typename tree::iterator					iterator;
			typedef typename tree::const_iterator 			const_iterator;
			typedef typename tree::reverse_iterator			reverse_iterator;
			typedef typename tree::const_reverse_iterator	const_reverse_iterator;
			typedef typename tree::size_type				size_type;
			typedef typename tree::difference_type			difference_type;

			explicit map(const Compare& comp = Compare(), const Allocator& = Allocator());
			template <class InputIterator>
			map(InputIterator first, InputIterator last, const Compare& comp = Compare(), const Allocator& = Allocator());
			map(const map<Key,T,Compare,Allocator>& x);
			~map();
			map<Key,T,Compare,Allocator>& operator=(const map<Key,T,Compare,Allocator>& x);
			allocator_type get_allocator() const;
			// iterators:
			iterator				begin();
			const_iterator			begin() const;
			iterator				end();
			const_iterator			end() const;
			reverse_iterator		rbegin();
			const_reverse_iterator	rbegin() const;
			reverse_iterator		rend();
			const_reverse_iterator	rend() const;
			// capacity:
			bool		empty() const;
			size_type	size() const;
			size_type	max_size() const;
			// element access:
			mapped_type& at(const key_type& key);
			const mapped_type& at(const key_type& key) const;
			mapped_type& operator[](const key_type& x);
			// modifiers:
			pair<iterator, bool>	insert(const value_type& x);
			iterator				insert(iterator position, const value_type& x);
			template <class InputIterator>
			void					insert(InputIterator first, InputIterator last);
			void		erase(iterator position);
			size_type	erase(const key_type& x);
			void		erase(iterator first, iterator last);
			void		swap(map<Key,T,Compare,Allocator>& other);
			void		clear();
			// observers:
			key_compare		key_comp() const;
			value_compare	value_comp() const;
			// map operations:
			iterator		find(const key_type& x);
			const_iterator	find(const key_type& x) const;
			size_type		count(const key_type& x) const;
			iterator		lower_bound(const key_type& x);
			const_iterator	lower_bound(const key_type& x) const;
			iterator		upper_bound(const key_type& x);
			const_iterator	upper_bound(const key_type& x) const;
			pair<iterator,iterator>				equal_range(const key_type& x);
			pair<const_iterator,const_iterator>	equal_range(const key_type& x) const;
		private:
			tree			_tree;
	};
	template <class Key, class T, class Compare, class Allocator>
	bool operator==(const map<Key,T,Compare,Allocator>& x, const map<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator< (const map<Key,T,Compare,Allocator>& x, const map<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator!=(const map<Key,T,Compare,Allocator>& x, const map<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator> (const map<Key,T,Compare,Allocator>& x, const map<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator>=(const map<Key,T,Compare,Allocator>& x, const map<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator<=(const map<Key,T,Compare,Allocator>& x, const map<Key,T,Compare,Allocator>& y);
	// specialized algorithms:
	template <class Key, class T, class Compare, class Allocator>
	void swap(map<Key,T,Compare,Allocator>& x, map<Key,T,Compare,Allocator>& y);

	// Multimap
	template <class Key, class T, class Compare = less<Key>, class Allocator = std::allocator<pair<const Key, T> > >
	class multimap
	{
		public:
			// types:
			typedef Key					key_type;
			typedef T					mapped_type;
			typedef pair<const Key,T>	value_type;
			typedef Compare				key_compare;
			typedef Allocator			allocator_type;

			typedef typename Allocator::reference		reference;
			typedef typename Allocator::const_reference const_reference;
			typedef typename Allocator::pointer			pointer;
			typedef typename Allocator::const_pointer	const_pointer;

			class value_compare : public binary_function<value_type,value_type,bool>
			{
				friend class multimap;
				protected:
					Compare comp;
					value_compare(Compare c) : comp(c) {}
				public:
					bool operator()(const value_type& x, const value_type& y) const
					{
						return comp(x.first, y.first);
					}
			};
		private:
			typedef detail::rbtree<Key,
				pair<const Key,T>,
				detail::select_first<pair<const Key, T> >,
				Compare,
				Allocator>									tree;
		public:
			// types
			typedef typename tree::iterator					iterator;
			typedef typename tree::const_iterator 			const_iterator;
			typedef typename tree::reverse_iterator			reverse_iterator;
			typedef typename tree::const_reverse_iterator	const_reverse_iterator;
			typedef typename tree::size_type				size_type;
			typedef typename tree::difference_type			difference_type;

			// construct/copy/destroy:
			explicit multimap(const Compare& comp = Compare(), const Allocator& = Allocator());
			template <class InputIterator>
			multimap(InputIterator first, InputIterator last, const Compare& comp = Compare(),const Allocator& = Allocator());
			multimap(const multimap<Key,T,Compare,Allocator>& x);
			~multimap();
			multimap<Key,T,Compare,Allocator>& operator=(const multimap<Key,T,Compare,Allocator>& x);
			allocator_type get_allocator() const;
			// iterators:
			iterator				begin();
			const_iterator			begin() const;
			iterator				end();
			const_iterator			end() const;
			reverse_iterator		rbegin();
			const_reverse_iterator	rbegin() const;
			reverse_iterator		rend();
			const_reverse_iterator	rend() const;
			// capacity:
			bool		empty() const;
			size_type	size() const;
			size_type	max_size() const;
			// modifiers:
			iterator	insert(const value_type& x);
			iterator	insert(iterator position, const value_type& x);
			template <class InputIterator>
			void		insert(InputIterator first, InputIterator last);
			void		erase(iterator position);
			size_type	erase(const key_type& x);
			void		erase(iterator first, iterator last);
			void		swap(multimap<Key,T,Compare,Allocator>&);
			void		clear();
			// observers:
			key_compare		key_comp() const;
			value_compare	value_comp() const;
			// map operations:
			iterator		find(const key_type& x);
			const_iterator	find(const key_type& x) const;
			size_type		count(const key_type& x) const;
			iterator		lower_bound(const key_type& x);
			const_iterator	lower_bound(const key_type& x) const;
			iterator		upper_bound(const key_type& x);
			const_iterator	upper_bound(const key_type& x) const;
			pair<iterator,iterator>				equal_range(const key_type& x);
			pair<const_iterator,const_iterator>	equal_range(const key_type& x) const;
		private:
			tree			_tree;
	};
	template <class Key, class T, class Compare, class Allocator>
	bool operator==(const multimap<Key,T,Compare,Allocator>& x, const multimap<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator< (const multimap<Key,T,Compare,Allocator>& x, const multimap<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator!=(const multimap<Key,T,Compare,Allocator>& x, const multimap<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator> (const multimap<Key,T,Compare,Allocator>& x, const multimap<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator>=(const multimap<Key,T,Compare,Allocator>& x, const multimap<Key,T,Compare,Allocator>& y);
	template <class Key, class T, class Compare, class Allocator>
	bool operator<=(const multimap<Key,T,Compare,Allocator>& x, const multimap<Key,T,Compare,Allocator>& y);
	// specialized algorithms:
	template <class Key, class T, class Compare, class Allocator>
	void swap(multimap<Key,T,Compare,Allocator>& x, multimap<Key,T,Compare,Allocator>& y);
}

#include "map.tpp"
#include "multimap.tpp"

#endif