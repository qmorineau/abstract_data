#ifndef BENCH_ELEMENT_ACCESS_TPP
#define BENCH_ELEMENT_ACCESS_TPP

template <class C>
struct bench_at
{
	static void run(const std::string& name)
    {
        typedef typename C::reference reference;
        typedef typename C::const_reference const_reference;
        C c = fill_n<C>(1000);
		do_not_optimize(&c);
        {
            TimerAccum t(name + "::at() &");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						reference ref = c.at(0);
						do_not_optimize(&ref);
						clobber();
						ref = c.at(500);
						do_not_optimize(&ref);
						clobber();
						ref = c.at(999);
						do_not_optimize(&ref);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
        {
            TimerAccum t(name + "::at() const&");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						const_reference ref1 = c.at(0);
						do_not_optimize(&ref1);
						clobber();
						const_reference ref2 = c.at(500);
						do_not_optimize(&ref2);
						clobber();
						const_reference ref3 = c.at(999);
						do_not_optimize(&ref3);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
    }
};

template <class C>
struct bench_operator_square_bracket
{
	static void run(const std::string& name)
    {
        typedef typename C::reference reference;
        typedef typename C::const_reference const_reference;
        C c = fill_n<C>(1000);
		do_not_optimize(&c);
        {
            TimerAccum t("& " + name + "::operator[]");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						reference ref = c[0];
						do_not_optimize(&ref);
						clobber();
						ref = c[500];
						do_not_optimize(&ref);
						clobber();
						ref = c[999];
						do_not_optimize(&ref);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
        {
            TimerAccum t("const&" + name + "::operator[]");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						const_reference ref1 = c[0];
						do_not_optimize(&ref1);
						clobber();
						const_reference ref2 = c[500];
						do_not_optimize(&ref2);
						clobber();
						const_reference ref3 = c[999];
						do_not_optimize(&ref3);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
    }
};

template <class C>
struct bench_map_at
{
	static void run(const std::string& name)
    {
        typedef typename C::mapped_type mapped_type;
		typedef typename C::key_type key_type;
		key_type key1 = generate_value<C>(0).first;
		key_type key2 = generate_value<C>(500).first;
		key_type key3 = generate_value<C>(999).first;
		key_type key4 = generate_value<C>(777).first;
        C c = fill_n<C>(1000);
		do_not_optimize(&c);
        {
            TimerAccum t("mapped_type& " + name + "::at()");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						mapped_type& ref = c.at(key1);
						do_not_optimize(&ref);
						clobber();
						ref = c.at(key2);
						do_not_optimize(&ref);
						clobber();
						ref = c.at(key3);
						do_not_optimize(&ref);
						clobber();
						ref = c.at(key4);
						do_not_optimize(&ref);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
        {
            TimerAccum t("const mapped_type& " + name + "::at() const");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						const mapped_type& ref1 = c.at(key1);
						do_not_optimize(&ref1);
						clobber();
						const mapped_type& ref2 = c.at(key2);
						do_not_optimize(&ref2);
						clobber();
						const mapped_type& ref3 = c.at(key3);
						do_not_optimize(&ref3);
						clobber();
						const mapped_type& ref4 = c.at(key4);
						do_not_optimize(&ref4);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
	}
};

template <class C>
struct bench_map_operator_square_bracket
{
	static void run(const std::string& name)
    {
        typedef typename C::mapped_type mapped_type;
		typedef typename C::key_type key_type;
        C c = fill_n<C>(1000);
		do_not_optimize(&c);
        TimerAccum t("mapped_type " + name + "::operator[]");
		do
		{
			key_type key1 = generate_value<C>(0).first;
			key_type key2 = generate_value<C>(500).first;
			key_type key3 = generate_value<C>(999).first;
			key_type key4 = generate_value<C>(777).first;
			size_t size = 1000;
			{
				Accum acc(*t);
				for (size_t i = 0; i < size; ++i)
				{
					mapped_type ref = c[key1];
					do_not_optimize(&ref);
					clobber();
					ref = c[key2];
					do_not_optimize(&ref);
					clobber();
					ref = c[key3];
					do_not_optimize(&ref);
					clobber();
					ref = c[key4];
					do_not_optimize(&ref);
					clobber();
				}
			}
			t.addIterations(size);
		} while (!t.isEnoughTime());
	}
};

template <class C>
struct bench_front
{
	static void run(const std::string& name)
    {
        typedef typename C::reference reference;
        typedef typename C::const_reference const_reference;
        C c = fill_n<C>(10000);
		do_not_optimize(&c);
        {
            TimerAccum t("& " + name + "::front()");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						reference ref = c.front();
						do_not_optimize(&ref);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
        {
            TimerAccum t("const& " + name + "::front()");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						const_reference ref = c.front();
						do_not_optimize(&ref);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
    }
};

template <class C>
struct bench_back
{
	static void run(const std::string& name)
    {
        typedef typename C::reference reference;
        typedef typename C::const_reference const_reference;
        C c = fill_n<C>(10000);
		do_not_optimize(&c);
        {
            TimerAccum t("& " + name + "::back()");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						reference ref = c.back();
						do_not_optimize(&ref);
						clobber();
					}	
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
        {
            TimerAccum t("const& " + name + "::back()");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						const_reference ref = c.back();
						do_not_optimize(&ref);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
    }
};

template <class C>
struct bench_data
{
	static void run(const std::string& name)
    {
        typedef typename C::value_type value_type;
        C c = fill_n<C>(10000);
		do_not_optimize(&c);
        {
            TimerAccum t("T* " + name + "::data()");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						value_type* data = c.data();
						do_not_optimize(data);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
        {
            TimerAccum t("const T* " + name + "::data()");
			do
			{
				size_t size = 1000;
				{
					Accum acc(*t);
					for (size_t i = 0; i < size; ++i)
					{
						const value_type* data = c.data();
						do_not_optimize(data);
						clobber();
					}
				}
				t.addIterations(size);
			} while (!t.isEnoughTime());
        }
    }
};

template <class C>
struct bench_top
{
	static void run(const std::string& name)
    {
		typedef typename C::reference reference;
		typedef typename C::const_reference const_reference;
		size_t size = 1000;
		std::string elems[2] = {"10000", "1"};
		for (size_t i = 1; i <= 10000; i += 9999)
		{
        	C c = fill_n<C>(i);
			do_not_optimize(&c);
			{
				TimerAccum t("T& " + name + "::top() | " + elems[i == 1] + " elem");
				do
				{
					{
						Accum acc(*t);
						for (size_t i = 0; i < size; ++i)
						{
							reference data = c.top();
							do_not_optimize(data);
							clobber();
						}
					}
					t.addIterations(size);
				} while (!t.isEnoughTime());
			}
			{
				TimerAccum t("const T& " + name + "::top() const | " + elems[i == 1] +" elem");
				do
				{
					{
						Accum acc(*t);
						for (size_t i = 0; i < size; ++i)
						{
							const_reference data = c.top();
							do_not_optimize(data);
							clobber();
						}
					}
					t.addIterations(size);
				} while (!t.isEnoughTime());
			}
		}
	}
};

template <class C>
void bench_element_access(const std::string& name)
{
    RUN_BENCH_IF(has_at, bench_at, C, name);
    RUN_BENCH_IF(has_operator_square_bracket, bench_operator_square_bracket, C, name);
	RUN_BENCH_IF(has_map_at, bench_map_at, C, name);
	RUN_BENCH_IF(has_map_operator_square_bracket, bench_map_operator_square_bracket, C, name);
    RUN_BENCH_IF(has_front, bench_front, C, name);
    RUN_BENCH_IF(has_back, bench_back, C, name);
    RUN_BENCH_IF(has_data, bench_data, C, name);
    RUN_BENCH_IF(has_top, bench_top, C, name);
}

#endif