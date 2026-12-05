//Two alternatives with the same cv-stripped type make the match ambiguous: the
//engine cannot tell which one the value belongs to, so the converting assignment
//is removed instead of silently picking the first.
//
//The variant is default constructed on purpose, so the only rejected expression
//is the assignment.
//
//This item expects a compile error. If it ever compiles, the ambiguity check
//stopped working.
#include "cepo/variant.hpp"

int main()
{
	cepo::variant<int, const int> value;
	value = 2;
	return 0;
}
