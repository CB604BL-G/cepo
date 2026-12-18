//Every invocation of the visitor has to produce the same return type. Here
//the int overload returns int while the long overload returns long, which is
//a mismatch rather than a common result type.
#include "cepo/variant.hpp"

struct mixed_returns
{
	int operator()(int) const { return 0; }
	long operator()(long) const { return 0; }
};

int main()
{
	cepo::variant<int, long> value(1);
	cepo::visit(mixed_returns(), value);
	return 0;
}
