//A type that matches no alternative must be refused by substitution, not by an
//error inside the header: the converting assignment disappears from the overload
//set and the caller sees "no matching function".
//
//This item expects a compile error. If it ever compiles, the gate stopped
//working.
#include "cepo/variant.hpp"

struct unrelated
{
};

int main()
{
	cepo::variant<int, double> value(1);
	value = unrelated{};
	return 0;
}
