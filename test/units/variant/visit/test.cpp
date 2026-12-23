//visit must preserve the variant's value category and cv-qualification when
//calling the visitor, allow a common return type (including references and
//void), forward the visitor without copies, and throw bad_variant_access when
//the variant is valueless.
#include "cepo/variant.hpp"

#include <cstdio>
#include <string>
#include <type_traits>
#include <utility>

using cepo::variant;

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

	struct category_visitor
	{
		int operator()(int&) const { return 1; }
		int operator()(const int&) const { return 2; }
		int operator()(int&&) const { return 3; }
		int operator()(const int&&) const { return 4; }

		int operator()(std::string&) const { return 5; }
		int operator()(const std::string&) const { return 6; }
		int operator()(std::string&&) const { return 7; }
		int operator()(const std::string&&) const { return 8; }
	};

	struct left
	{
		int value;
	};

	struct right
	{
		int value;
	};

	struct reference_visitor
	{
		int& operator()(left& x) const { return x.value; }
		int& operator()(right& x) const { return x.value; }
		const int& operator()(const left& x) const { return x.value; }
		const int& operator()(const right& x) const { return x.value; }
	};

	struct void_visitor
	{
		int* out;

		void operator()(int v) const { *out = v * 10; }
		void operator()(const std::string& s) const
		{
			*out = static_cast<int>(s.size());
		}
	};

	struct counting_visitor
	{
		int calls;

		counting_visitor() : calls(0) {}

		int operator()(int) { ++calls; return 1; }
		int operator()(const std::string&) { ++calls; return 2; }
	};

	struct move_only_visitor
	{
		move_only_visitor() {}
		move_only_visitor(const move_only_visitor&) = delete;
		move_only_visitor& operator=(const move_only_visitor&) = delete;

		int operator()(int&&) && { return 11; }
		int operator()(std::string&&) && { return 22; }
	};

	struct throwing_payload
	{
		static bool should_throw;
		int value;

		explicit throwing_payload(int v) : value(v)
		{
			if (should_throw)
				throw 1;
		}
	};

	bool throwing_payload::should_throw = false;

	struct valueless_visitor
	{
		int operator()(const throwing_payload&) const { return 1; }
		int operator()(int) const { return 2; }
	};

	struct nothrow_visitor
	{
		int operator()(int) const noexcept { return 1; }
		int operator()(const std::string&) const noexcept { return 2; }
	};
}

#define CHECK(expr) check(static_cast<bool>(expr), #expr, __LINE__)

static_assert(noexcept(nothrow_visitor()(1)),
	"the nothrow visitor overloads are noexcept");
static_assert(!noexcept(cepo::visit(nothrow_visitor(),
	std::declval<variant<int, std::string>&>())),
	"visit is not noexcept even when every visitor call is noexcept");

int main()
{
	using value_variant = variant<int, std::string>;
	value_variant v(3);
	const value_variant& cv = v;
	category_visitor categories;

	CHECK(cepo::visit(categories, v) == 1);
	CHECK(cepo::visit(category_visitor(), v) == 1);
	CHECK(cepo::visit(categories, cv) == 2);
	CHECK(cepo::visit(categories, std::move(v)) == 3);
	CHECK(cepo::visit(categories, std::move(cv)) == 4);
	CHECK(v.index() == 0);
	CHECK(cepo::get<0>(v) == 3);

	v = std::string("cepo");
	CHECK(cepo::visit(categories, v) == 5);
	CHECK(cepo::visit(categories, cv) == 6);
	CHECK(cepo::visit(categories, std::move(v)) == 7);
	CHECK(cepo::visit(categories, std::move(cv)) == 8);
	CHECK(v.index() == 1);
	CHECK(cepo::get<1>(v) == "cepo");

	using pair_variant = variant<left, right>;
	pair_variant pair(left{1});
	CHECK(pair.index() == 0);
	static_assert(std::is_same<decltype(cepo::visit(reference_visitor(), pair)), int&>::value,
		"visit lvalue reference result");
	cepo::visit(reference_visitor(), pair) = 10;
	CHECK(cepo::get<left>(pair).value == 10);
	pair.emplace<right>(right{2});
	CHECK(pair.index() == 1);
	cepo::visit(reference_visitor(), pair) = 20;
	CHECK(cepo::get<right>(pair).value == 20);
	const pair_variant& cpair = pair;
	static_assert(std::is_same<decltype(cepo::visit(reference_visitor(), cpair)),
		const int&>::value, "visit const reference result");
	CHECK(cepo::visit(reference_visitor(), cpair) == 20);

	int out = 0;
	void_visitor record{&out};
	static_assert(std::is_same<decltype(cepo::visit(record, v)), void>::value,
		"visit void result");
	cepo::visit(record, v);
	CHECK(out == 4);
	v = 7;
	out = 0;
	cepo::visit(record, v);
	CHECK(out == 70);
	out = 0;
	cepo::visit(record, cv);
	CHECK(out == 70);

	counting_visitor counter;
	CHECK(cepo::visit(counter, v) == 1);
	CHECK(counter.calls == 1);
	v = std::string("abc");
	CHECK(cepo::visit(counter, v) == 2);
	CHECK(counter.calls == 2);

	v = 5;
	CHECK(cepo::visit(move_only_visitor(), std::move(v)) == 11);
	v = std::string("abc");
	CHECK(cepo::visit(move_only_visitor(), std::move(v)) == 22);

	using broken_variant = variant<throwing_payload, int>;
	broken_variant broken(5);
	throwing_payload::should_throw = true;
	bool threw = false;
	try
	{
		broken.emplace<0>(1);
	}
	catch (int)
	{
		threw = true;
	}
	throwing_payload::should_throw = false;
	CHECK(threw);
	CHECK(broken.is_valueless_by_exception());

	const broken_variant& cbroken = broken;
	valueless_visitor no_value;

	bool caught = false;
	try
	{
		(void)cepo::visit(no_value, broken);
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	caught = false;
	try
	{
		(void)cepo::visit(no_value, cbroken);
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	caught = false;
	try
	{
		(void)cepo::visit(no_value, std::move(broken));
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	caught = false;
	try
	{
		(void)cepo::visit(no_value, std::move(cbroken));
	}
	catch (const cepo::bad_variant_access&)
	{
		caught = true;
	}
	CHECK(caught);

	std::printf("visit: %s\n", g_fail == 0 ? "ok" : "failed");
	return g_fail == 0 ? 0 : 1;
}
