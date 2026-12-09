//Plain function types, function pointers and C style variadic functions share
//one member set: the return type, the pack of named parameters, and the
//category and qualifier flags.
#include "cepo/callable/traits.hpp"
#include "cepo/utility/type_pack.hpp"

#include <cstddef>
#include <cstdio>
#include <type_traits>

namespace
{
	int g_fail = 0;

	void check(bool cond, const char* expr, int line)
	{
		if (!cond)
		{
			std::printf("  FAIL: %s (line %d)\n", expr, line);
			++g_fail;
		}
	}
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

int main()
{
	using plain = cepo::callable_traits<int(char, long)>;
	CHECK((std::is_same<plain::return_type, int>::value));
	CHECK(plain::fixed_arg_count == 2);
	CHECK((std::is_same<plain::fixed_arg_types, cepo::type_pack<char, long>>::value));
	CHECK((std::is_same<plain::arg_type_at<0>, char>::value));
	CHECK((std::is_same<plain::arg_type_at<1>, long>::value));

	CHECK(plain::is_c_style_variadic_function == false);
	CHECK(plain::is_pointer_to_function == false);
	CHECK(plain::is_pointer_to_member_function == false);
	CHECK(plain::is_const_qualified == false);
	CHECK(plain::is_volatile_qualified == false);
	CHECK(plain::is_ref_qualified == false);
	CHECK(plain::is_lvalue_ref_qualified == false);
	CHECK(plain::is_rvalue_ref_qualified == false);

	//A void return and an empty parameter list are valid, so nothing may
	//assume the pack is non-empty.
	using nullary = cepo::callable_traits<void()>;
	CHECK((std::is_same<nullary::return_type, void>::value));
	CHECK(nullary::fixed_arg_count == 0);
	CHECK((std::is_same<nullary::fixed_arg_types, cepo::type_pack<>>::value));

	using pointer = cepo::callable_traits<void(*)(int)>;
	CHECK(pointer::is_pointer_to_function);
	CHECK(pointer::fixed_arg_count == 1);
	CHECK((std::is_same<pointer::return_type, void>::value));

	//The variable arguments are not part of the pack, only the named ones.
	using variadic = cepo::callable_traits<int(char, ...)>;
	CHECK(variadic::is_c_style_variadic_function);
	CHECK(variadic::fixed_arg_count == 1);
	CHECK((std::is_same<variadic::arg_type_at<0>, char>::value));

	using variadic_pointer = cepo::callable_traits<void(*)(int, ...)>;
	CHECK(variadic_pointer::is_pointer_to_function);
	CHECK(variadic_pointer::is_c_style_variadic_function);

	//An abominable function type keeps the qualifiers on top of the same set.
	using abominable = cepo::callable_traits<int(double) const &>;
	CHECK(abominable::is_const_qualified);
	CHECK(abominable::is_ref_qualified);
	CHECK(abominable::is_lvalue_ref_qualified);
	CHECK(abominable::is_rvalue_ref_qualified == false);
	CHECK(abominable::fixed_arg_count == 1);

	std::printf("callable.function_types: ok\n");
	return g_fail ? 1 : 0;
}
