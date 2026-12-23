//Variant alternatives must be unique. With duplicate types the class itself
//used to compile and the error surfaced only at the assignment that had to
//choose between the two identical alternatives. This item expects a compile
//error from the duplicate-type static assertion.
#include "cepo/variant.hpp"

int main()
{
	cepo::variant<int, int> value;
	return 0;
}
