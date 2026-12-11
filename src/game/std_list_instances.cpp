// std::list and std::vector instantiations whose bodies the game shares between element types
// (the same bytes serve every list of four-byte elements, for example).
#include <list>
#include <string>
#include <deque>
#include <map>
#include <vector>

template class std::list<int>;
template class std::list<std::string>;
template class std::vector<unsigned int>;
template class std::vector<std::string>;
template class std::map<int, int>;
template class std::map<std::string, int>;
template class std::deque<int>;
