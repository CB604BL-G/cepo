//A pointer to member function keeps everything a plain function type offers
//and adds the class the member belongs to.
#include "cepo/callable/traits.hpp"
#include "cepo/utility/type_pack.hpp"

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

struct owner {};

int main()
{
	using plain = cepo::callable_traits<int (owner::*)(long)>;
	CHECK((std::is_same<plain::class_type, owner>::value));
	CHECK(plain::is_pointer_to_member_function);
	CHECK(plain::is_pointer_to_function == false);
	CHECK(plain::fixed_arg_count == 1);
	CHECK((std::is_same<plain::return_type, int>::value));
	CHECK((std::is_same<plain::fixed_arg_types, cepo::type_pack<long>>::value));
	CHECK((std::is_same<plain::arg_type_at<0>, long>::value));

	//The class type is the class the member belongs to, never a qualified
	//form of it, whatever the function qualifiers are.
	using qualified = cepo::callable_traits<void (owner::*)() const &&>;
	CHECK((std::is_same<qualified::class_type, owner>::value));
	CHECK(qualified::is_const_qualified);
	CHECK(qualified::is_ref_qualified);
	CHECK(qualified::is_rvalue_ref_qualified);
	CHECK(qualified::is_lvalue_ref_qualified == false);
	CHECK(qualified::fixed_arg_count == 0);

	//The C style variadic form inherits the class type from the non variadic
	//one instead of restating it.
	using variadic = cepo::callable_traits<void (owner::*)(int, ...)>;
	CHECK((std::is_same<variadic::class_type, owner>::value));
	CHECK(variadic::is_pointer_to_member_function);
	CHECK(variadic::is_c_style_variadic_function);
	CHECK(variadic::fixed_arg_count == 1);

	std::printf("callable.member_pointer: ok\n");
	return g_fail ? 1 : 0;
}
