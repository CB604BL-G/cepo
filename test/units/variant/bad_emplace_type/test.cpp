//emplace<T> can only construct an alternative of the variant. long is not
//present in variant<int, std::string>, so the lookup must be rejected.
#include "cepo/variant.hpp"

#include <string>

int main()
{
	cepo::variant<int, std::string> value(1);
	value.emplace<long>(2);
	return 0;
}
