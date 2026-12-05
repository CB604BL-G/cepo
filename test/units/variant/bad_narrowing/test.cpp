//Narrowing conversions are filtered out of the overload set, so a value that
//would narrow into every alternative has no viable match at all. unsigned long
//into a variant of long and int is narrowing for both, which is why the
//assignment below must not compile.
//
//This item expects a compile error. If it ever compiles, the narrowing filter
//stopped working.
#include "cepo/variant.hpp"

int main()
{
	cepo::variant<long, int> value(1L);
	unsigned long wide = 1;
	value = wide;
	return 0;
}
