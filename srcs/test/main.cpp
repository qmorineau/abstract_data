#include "test.hpp"

void test()
{
	ns::vector<ns::pair<std::string, std::string> > v;
	v.push_back(ns::make_pair("ellnm", ""));
	v.push_back(ns::make_pair("", ""));
	v.push_back(ns::make_pair("amigo de la tornada", ""));
	v.push_back(ns::make_pair("amigo de la tornada", ""));
	v.push_back(ns::make_pair("hopkm", ""));
	v.push_back(ns::make_pair("oqhnw", ""));
	v.push_back(ns::make_pair("kuewh", ""));
	v.push_back(ns::make_pair("qmgbb", ""));
	v.push_back(ns::make_pair("qcljj", ""));
	v.push_back(ns::make_pair("vswmd", ""));
	v.push_back(ns::make_pair("qtbxi", ""));
	v.push_back(ns::make_pair("mvtrr", ""));
	v.push_back(ns::make_pair("ljptn", ""));
	v.push_back(ns::make_pair("nfwzq", ""));
	v.push_back(ns::make_pair("jmafa", ""));
	v.push_back(ns::make_pair("rrwso", ""));

	// ns::map<std::string, std::string> m(v.begin(), v.end());

	// print<ns::map<std::string, std::string> >(m);

	ns::map<std::string, std::string> m;

	for (ns::vector<ns::pair<std::string, std::string> >::iterator it = v.begin();
	     it != v.end(); ++it)
	{
	    m.insert(*it);
	    std::cout << "size: " << m.size() << std::endl;
	}
}

std::size_t ThrowingCounter::count = 0;
std::size_t ThrowingCounter::limit = 10;
bool		ThrowingCounter::enabled = true;

int main()
{
	// test();
	// return 0;
	std::cout << "=======================================" << std::endl 
	<< "Testing ::containers" << std::endl
	<< "=======================================" << std::endl << std::endl;
	std::cout << "=======================================" << std::endl 
	<< "Generic Test" << std::endl
	<< "=======================================" << std::endl << std::endl;
	// test_exceptions();
	// test_iterators();
	// test_helpers();
	// test_sequence_container<ns::vector>("vector");
	// test_sequence_container<ns::deque>("deque");
	// test_sequence_container<ns::list>("list");
	test_map_associative_container<ns::map>("map");
	// test_map_associative_container<ns::multimap>("multimap");
	// test_set_associative_container<ns::set>("set");
	// test_set_associative_container<ns::multiset>("multiset");

	// test_container_adaptor<ns::stack>("stack", STACK);
	// test_container_adaptor<ns::queue>("queue", QUEUE);

	std::cout << "=======================================" << std::endl 
	<< "Specific Test" << std::endl
	<< "=======================================" << std::endl << std::endl;
	// test_vector();
	// test_deque();
	// test_list();
	
	// test_map();
	// test_set();
	// test_multimap();
	// test_multiset();

	// test_stack();
	// test_queue();
	// test_priority_queue();
	return (0);
}
