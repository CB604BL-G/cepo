//holds_alternative<T> requires T to be one of the variant alternatives and
//uses the same exact lookup as get<T>, so long must be rejected.
#include "cepo/variant.hpp"

#include <string>

int main()
{
	cepo::variant<int, std::string> value(1);
	return cepo::holds_alternative<long>(value) ? 1 : 0;
}
