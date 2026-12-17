#ifndef RBTREE_ITERATOR_HPP
#define RBTREE_ITERATOR_HPP

#include "iterator.hpp"
#include "cstddef.hpp"

#include "rbtree_node.hpp"
#include "rbtree_helpers.hpp"

namespace ft
{
	namespace detail
	{
		template <class T, class Pointer = T*, class Reference = T&>
		class rbtree_iterator : public iterator<bidirectional_iterator_tag, T, ptrdiff_t, Pointer, Reference>
		{
			public:
				typedef Pointer						pointer;
				typedef Reference					reference;
				typedef T 							value_type;
				typedef ptrdiff_t					difference_type;
				typedef bidirectional_iterator_tag	iterator_category;

				// construct / destruct / copy
				rbtree_iterator(void);
				rbtree_iterator(rbtree_node_value<T>* p, const rbtree_node_base<T>* header);
				template <class T2, class Pointer2, class Reference2>
				rbtree_iterator(const rbtree_iterator<T2, Pointer2, Reference2>& other);
				~rbtree_iterator();
				rbtree_iterator& operator=(const rbtree_iterator& other);

				// input_iterator (== && !=)
				reference operator*(void) const;
				pointer operator->(void) const;
		
				// forward_iterator (default constructor)

				// bidirectional_iterator
				rbtree_iterator& operator++(void);
				rbtree_iterator operator++(int);
				rbtree_iterator& operator--(void);
				rbtree_iterator operator--(int);

				// getter
				rbtree_node_value<T>* base(void) const;
			private:
				template <class T2, class Pointer2, class Reference2>
				friend class rbtree_iterator;

				rbtree_node_value<T>*		_current;
				const rbtree_node_base<T>*	_header;
		};

		// non-members

		template <class T, class Pointer1, class Reference1, class Pointer2, class Reference2>
		bool operator==(const rbtree_iterator<T, Pointer1, Reference1>& x, const rbtree_iterator<T, Pointer2, Reference2>& y);
		
		template <class T, class Pointer1, class Reference1, class Pointer2, class Reference2>
		bool operator!=(const rbtree_iterator<T, Pointer1, Reference1>& x, const rbtree_iterator<T, Pointer2, Reference2>& y);
	}
}

#include "rbtree_iterator.tpp"

#endif