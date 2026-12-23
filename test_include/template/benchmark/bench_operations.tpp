#ifndef BENCH_OPERATIONS_TPP
#define BENCH_OPERATIONS_TPP

template <class C>
struct bench_splice_list
{
	static void run(const std::string& name)
    {
		typedef typename C::value_type value_type;
		typedef typename C::iterator iterator;
		size_t iter = 1000;
		size_t size = 10;
		{
			TimerAccum t(name + "::splice(pos, list)");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					value_type v = generate_value<C>(i);
					C other(size, v);
					do_not_optimize(&other);
					C c = fill_n<C>(size);
					do_not_optimize(&c);
					iterator pos = c.begin();
					{
						Accum acc(*t);
						c.splice(pos, other);
					}
					clobber();
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
	}
};

template <class C>
struct bench_splice_elem
{
	static void run(const std::string& name)
    {
		typedef typename C::value_type value_type;
		typedef typename C::iterator iterator;
		size_t iter = 1000;
		size_t size = 10;
		{
			TimerAccum t(name + "::splice(pos, list, it) different list");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					value_type v = generate_value<C>(i);
					C other(1, v);
					do_not_optimize(&other);
					C c = fill_n<C>(size);
					do_not_optimize(&c);
					iterator pos = c.begin();
					iterator it = other.begin();
					{
						Accum acc(*t);
						c.splice(pos, other, it);
					}
					clobber();
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
		{
			TimerAccum t(name + "::splice(pos, list, it) same list");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					C c = fill_n<C>(size);
					do_not_optimize(&c);
					iterator pos = c.begin();
					iterator it = c.begin();
					std::advance(it, size / 2);
					{
						Accum acc(*t);
						c.splice(pos, c, it);
					}
					clobber();
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
	}
};

template <class C>
struct bench_splice_it
{
	static void run(const std::string& name)
    {
		typedef typename C::value_type value_type;
		typedef typename C::iterator iterator;
		size_t iter = 1000;
		size_t size = 10;
		{
			TimerAccum t(name + "::splice(pos, list, first, last) different list");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					value_type v = generate_value<C>(i);
					C other(size, v);
					do_not_optimize(&other);
					C c = fill_n<C>(size);
					do_not_optimize(&c);
					iterator pos = c.begin();
					iterator first = other.begin();
					iterator last = other.end();
					{
						Accum acc(*t);
						c.splice(pos, other, first, last);
					}
					clobber();
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
		{
			TimerAccum t(name + "::splice(pos, list, first, last) same list");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					C c = fill_n<C>(size);
					do_not_optimize(&c);
					iterator pos = c.begin();
					iterator first = c.begin();
					std::advance(first, size / 3);
					iterator last = first;
					std::advance(last, size / 3);
					{
						Accum acc(*t);
						c.splice(pos, c, first, last);
					}
					clobber();
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
	}
};

template <class C>
struct bench_merge
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_merge_comp
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_remove
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_remove_if
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_reverse
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_unique
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_unique_pred
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};


template <class C>
struct bench_sort
{
	static void run(const std::string& name)
    {
		TimerAccum t(name + "::sort()");
		std::vector<typename C::value_type> v;
        for (size_t i = 1000; i > 0; --i)
			v.push_back(generate_value<C>(i));
		do
		{
			for (size_t i = 0; i < 100; ++i)
			{
				C c(v.begin(), v.end());
				do_not_optimize(&c);
				{
					Accum acc(*t);
					c.sort();
				}
				clobber();
			}
			t.addIterations(100);
		} while (!t.isEnoughTime());
	}
};

template <class C>
struct bench_sort_comp
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_find
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_count
{
	static void run(const std::string& name)
    {
        (void) name;
		// todo
	}
};

template <class C>
struct bench_lower_bound
{
	static void run(const std::string& name)
    {
		typedef typename C::key_type key_type;
		typedef typename C::iterator iterator;
		typedef typename C::const_iterator const_iterator;
		size_t iter = 10000;
		size_t size = 10000;
		std::vector<key_type> keys;
		for (size_t i = 0; i < iter; ++i)
			keys.push_back(new_value<key_type>(i));
		C c = fill_n<C>(size);
		do_not_optimize(&c);
		const C& const_c = c;
		do_not_optimize(&const_c);
		{
			TimerAccum t(name + "::lower_bound(key_type)");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					Accum acc(*t);
					iterator ret = c.lower_bound(keys[i]);
					do_not_optimize(&ret);
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
		{
			TimerAccum t(name + "::lower_bound(key_type) const");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					Accum acc(*t);
					const_iterator ret = const_c.lower_bound(keys[i]);
					do_not_optimize(&ret);
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
	}
};

template <class C>
struct bench_upper_bound
{
	static void run(const std::string& name)
    {
		typedef typename C::key_type key_type;
		typedef typename C::iterator iterator;
		typedef typename C::const_iterator const_iterator;
		size_t iter = 10000;
		size_t size = 10000;
		std::vector<key_type> keys;
		for (size_t i = 0; i < iter; ++i)
			keys.push_back(new_value<key_type>(i));
		C c = fill_n<C>(size);
		do_not_optimize(&c);
		const C& const_c = c;
		do_not_optimize(&const_c);
		{
			TimerAccum t(name + "::upper_bound(key_type)");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					Accum acc(*t);
					iterator ret = c.upper_bound(keys[i]);
					do_not_optimize(&ret);
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
		{
			TimerAccum t(name + "::upper_bound(key_type) const");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					Accum acc(*t);
					const_iterator ret = const_c.upper_bound(keys[i]);
					do_not_optimize(&ret);
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
	}
};

template <class C>
struct bench_equal_range
{
	static void run(const std::string& name)
    {
		typedef typename C::key_type key_type;
		typedef typename C::iterator iterator;
		typedef typename C::const_iterator const_iterator;
		size_t iter = 10000;
		size_t size = 10000;
		std::vector<key_type> keys;
		for (size_t i = 0; i < iter; ++i)
			keys.push_back(new_value<key_type>(i));
		C c = fill_n<C>(size);
		do_not_optimize(&c);
		const C& const_c = c;
		do_not_optimize(&const_c);
		{
			TimerAccum t(name + "::equal_range(key_type)");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					Accum acc(*t);
					ns::pair<iterator, iterator> ret = c.equal_range(keys[i]);
					do_not_optimize(&ret);
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
		{
			TimerAccum t(name + "::equal_range(key_type) const");
			do
			{
				for (size_t i = 0; i < iter; ++i)
				{
					Accum acc(*t);
					ns::pair<const_iterator, const_iterator> ret = const_c.equal_range(keys[i]);
					do_not_optimize(&ret);
				}
				t.addIterations(iter);
			} while (!t.isEnoughTime());
		}
	}
};

template <class C>
void bench_operations(const std::string& name)
{
	RUN_BENCH_IF(has_splice, bench_splice_list, C, name);
	RUN_BENCH_IF(has_splice, bench_splice_elem, C, name);
	RUN_BENCH_IF(has_splice, bench_splice_it, C, name);
	RUN_BENCH_IF(has_merge, bench_merge, C, name);
	RUN_BENCH_IF(has_merge, bench_merge_comp, C, name);
	RUN_BENCH_IF(has_remove, bench_remove, C, name);
	RUN_BENCH_IF(has_remove_if, bench_remove_if, C, name);
	RUN_BENCH_IF(has_reverse, bench_reverse, C, name);
	RUN_BENCH_IF(has_unique, bench_unique, C, name);
	RUN_BENCH_IF(has_unique, bench_unique_pred, C, name);
	RUN_BENCH_IF(has_sort, bench_sort, C, name);
	RUN_BENCH_IF(has_sort, bench_sort_comp, C, name);
	RUN_BENCH_IF(has_find, bench_find, C, name);
	RUN_BENCH_IF(has_count, bench_count, C, name);
	RUN_BENCH_IF(has_lower_bound, bench_lower_bound, C, name);
	RUN_BENCH_IF(has_upper_bound, bench_upper_bound, C, name);
	RUN_BENCH_IF(has_equal_range, bench_equal_range, C, name);
}

#endif