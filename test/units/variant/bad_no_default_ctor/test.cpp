//The default constructor is removed when the first alternative cannot be default
//constructed, instead of being left in place to fail inside the header. The
//second alternative being default constructible must not rescue it.
//
//This item expects a compile error. If it ever compiles, the constraint on the
//default constructor stopped working.
#include "cepo/variant.hpp"

struct no_default
{
	no_default() = delete;

	explicit no_default(int)
	{
	}
};

int main()
{
	cepo::variant<no_default, int> value;
	return 0;
}
