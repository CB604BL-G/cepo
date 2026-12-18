//T must be an object type: optional<T> is ill-formed for references.
#include "cepo/optional.hpp"

cepo::optional<int&> invalid;

int main()
{
	return 0;
}
