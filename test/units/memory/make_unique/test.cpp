//make_unique covers object construction, value initialization, argument
//forwarding, unbounded arrays with a size, and CEPO's bounded-array extension
//(whose result is still an owning std::unique_ptr<T[]>).
#include "cepo/memory/make_unique.hpp"

#include <cstdio>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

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

	struct tracked
	{
		static int copies;
		static int moves;
		int value;

		explicit tracked(int v = 0) : value(v) {}

		tracked(const tracked& other) : value(other.value)
		{
			++copies;
		}

		tracked(tracked&& other) noexcept : value(other.value)
		{
			other.value = -1;
			++moves;
		}
	};

	int tracked::copies = 0;
	int tracked::moves = 0;

	struct no_default
	{
		explicit no_default(int) {}
	};

	struct no_default_element
	{
		no_default_element() = delete;
		explicit no_default_element(int) {}
	};

	template<typename...>
	struct make_void
	{
		using type = void;
	};

	template<typename... Ts>
	using void_t = typename make_void<Ts...>::type;

	template<typename T, typename = void>
	struct can_make_default : std::false_type {};

	template<typename T>
	struct can_make_default<T, void_t<
		decltype(cepo::make_unique<T>())>> : std::true_type {};

	template<typename T, typename = void>
	struct can_make_with_int : std::false_type {};

	template<typename T>
	struct can_make_with_int<T, void_t<
		decltype(cepo::make_unique<T>(1))>> : std::true_type {};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(std::is_same<
	decltype(cepo::make_unique<int>()), std::unique_ptr<int>>::value,
	"object form returns unique_ptr<T>");
static_assert(std::is_same<
	decltype(cepo::make_unique<int[]>(3)), std::unique_ptr<int[]>>::value,
	"unbounded array returns unique_ptr<T[]>");
static_assert(std::is_same<
	decltype(cepo::make_unique<int[5]>()), std::unique_ptr<int[]>>::value,
	"bounded array also returns unique_ptr<T[]>");
static_assert(std::is_same<
	decltype(cepo::make_unique<int[2][3]>()), std::unique_ptr<int[][3]>>::value,
	"multi-dimensional bounded array keeps inner extent");
static_assert(can_make_default<int>::value, "int is default constructible");
static_assert(!can_make_default<no_default>::value,
	"no default constructor removes the object overload");
static_assert(can_make_with_int<no_default>::value,
	"explicit constructor is usable with an argument");
static_assert(!can_make_with_int<int[5]>::value,
	"bounded array overload takes no arguments");
static_assert(!can_make_default<no_default_element[3]>::value,
	"bounded array element must be default constructible");
static_assert(!noexcept(cepo::make_unique<int>()),
	"allocation is not noexcept");

int main()
{
	auto value = cepo::make_unique<int>();
	CHECK(value != nullptr);
	CHECK(*value == 0);

	auto initialized = cepo::make_unique<int>(7);
	CHECK(initialized != nullptr);
	CHECK(*initialized == 7);

	auto text = cepo::make_unique<std::string>(3, 'x');
	CHECK(text != nullptr);
	CHECK(*text == "xxx");

	auto dynamic = cepo::make_unique<int[]>(4);
	CHECK(dynamic != nullptr);
	CHECK(dynamic[0] == 0);
	dynamic[2] = 9;
	CHECK(dynamic[2] == 9);

	auto bounded = cepo::make_unique<int[3]>();
	CHECK(bounded != nullptr);
	CHECK(bounded[0] == 0);
	bounded[1] = 4;
	CHECK(bounded[1] == 4);

	auto multi = cepo::make_unique<int[2][3]>();
	CHECK(multi != nullptr);
	CHECK(multi[1][2] == 0);
	multi[0][1] = 5;
	CHECK(multi[0][1] == 5);

	auto multi_dynamic = cepo::make_unique<int[][3]>(2);
	CHECK(multi_dynamic != nullptr);
	CHECK(multi_dynamic[1][2] == 0);

	auto move_only = cepo::make_unique<std::unique_ptr<int>>(new int(11));
	CHECK(move_only != nullptr);
	CHECK(*move_only != nullptr);
	CHECK(**move_only == 11);

	tracked::copies = 0;
	tracked::moves = 0;
	tracked source(5);
	auto copied = cepo::make_unique<tracked>(source);
	CHECK(copied->value == 5);
	CHECK(tracked::copies == 1);
	CHECK(tracked::moves == 0);

	auto moved = cepo::make_unique<tracked>(std::move(source));
	CHECK(moved->value == 5);
	CHECK(tracked::copies == 1);
	CHECK(tracked::moves == 1);

	std::printf("make_unique: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
