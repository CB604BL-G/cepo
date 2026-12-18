//An array is not a valid variant alternative. It passes the object and
//destructible constraints, yet the resulting variant cannot be copied, so the
//array has to be rejected when the variant type is formed. This item expects
//a compile error from the array static assertion.
#include "cepo/variant.hpp"

int main()
{
	cepo::variant<int[2], long> value;
	return 0;
}
