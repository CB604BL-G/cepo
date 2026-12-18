//emplace<I> must reject an index that does not name an alternative when the
//return reference type is formed, just like get<I> and get_if<I>.
#include "cepo/variant.hpp"

#include <string>

int main()
{
	cepo::variant<int, std::string> value(1);
	value.emplace<2>(2);
	return 0;
}
