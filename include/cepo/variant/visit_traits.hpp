//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_VISIT_TRAITS_HPP
#define CEPO_VARIANT_VISIT_TRAITS_HPP

#include "cepo/callable/call.hpp"
#include "cepo/callable/call_result.hpp"
#include "cepo/callable/is_callable.hpp"
#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/variant/bad_variant_access.hpp"
#include <cstddef>
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

template<bool Callable, typename Visitor, typename Expected, typename Arg>
struct variant_visit_result_matches
	: std::false_type
{};

template<typename Visitor, typename Expected, typename Arg>
struct variant_visit_result_matches<true, Visitor, Expected, Arg>
	: std::is_same<
		Expected,
		typename ::cepo::call_result<Visitor, Arg>::type
	>
{};

struct variant_visit_invalid
{
	static constexpr bool valid = false;
	using result_type = void;
};

template<bool FirstCallable, typename Visitor, typename FirstArg, typename... Args>
struct variant_visit_base
	: variant_visit_invalid
{};

template<typename Visitor, typename FirstArg, typename... Args>
struct variant_visit_base<true, Visitor, FirstArg, Args...>
{
	using result_type = typename ::cepo::call_result<Visitor, FirstArg>::type;

	static constexpr bool valid =
		conjunction<
			variant_visit_result_matches<
				::cepo::is_callable<Visitor, Args>::value,
				Visitor,
				result_type,
				Args
			>...
		>::value;
};

template<bool Valid, typename Base>
struct variant_visit_result_selector
{
	using type = void;
};

template<typename Base>
struct variant_visit_result_selector<true, Base>
{
	using type = typename Base::result_type;
};

template<typename Visitor, typename... Args>
struct variant_visit_traits
	: variant_visit_invalid
{};

template<typename Visitor, typename FirstArg, typename... Args>
struct variant_visit_traits<Visitor, FirstArg, Args...>
{
private:
	using base = variant_visit_base<
		::cepo::is_callable<Visitor, FirstArg>::value,
		Visitor,
		FirstArg,
		Args...
	>;

public:
	static constexpr bool valid = base::valid;
	using result_type =
		typename variant_visit_result_selector<base::valid, base>::type;
};

struct variant_visit_lvalue_policy
{
	using address_type = void*;

	template<typename T>
	static T& cast(void* address) noexcept
	{
		return *static_cast<T*>(address);
	}
};

struct variant_visit_const_lvalue_policy
{
	using address_type = const void*;

	template<typename T>
	static const T& cast(const void* address) noexcept
	{
		return *static_cast<const T*>(address);
	}
};

struct variant_visit_rvalue_policy
{
	using address_type = void*;

	template<typename T>
	static T&& cast(void* address) noexcept
	{
		return static_cast<T&&>(*static_cast<T*>(address));
	}
};

struct variant_visit_const_rvalue_policy
{
	using address_type = const void*;

	template<typename T>
	static const T&& cast(const void* address) noexcept
	{
		return static_cast<const T&&>(*static_cast<const T*>(address));
	}
};

template<typename R, bool IsVoid>
struct variant_visit_invoke;

template<typename R>
struct variant_visit_invoke<R, false>
{
	template<typename Visitor, typename Arg>
	static R call(Visitor&& visitor, Arg&& arg)
	{
		return ::cepo::call(
			std::forward<Visitor>(visitor),
			std::forward<Arg>(arg));
	}
};

template<typename R>
struct variant_visit_invoke<R, true>
{
	template<typename Visitor, typename Arg>
	static void call(Visitor&& visitor, Arg&& arg)
	{
		::cepo::call(
			std::forward<Visitor>(visitor),
			std::forward<Arg>(arg));
	}
};

template<typename R, bool IsVoid, typename Policy, typename Visitor, typename... Ts>
struct variant_visit_dispatch;

template<typename R, bool IsVoid, typename Policy, typename Visitor>
struct variant_visit_dispatch<R, IsVoid, Policy, Visitor>
{
	static R apply(
		std::size_t,
		Visitor&&,
		typename Policy::address_type)
	{
		throw ::cepo::bad_variant_access();
	}
};

template<
	typename R,
	bool IsVoid,
	typename Policy,
	typename Visitor,
	typename T,
	typename... Ts>
struct variant_visit_dispatch<R, IsVoid, Policy, Visitor, T, Ts...>
{
	static R apply(
		std::size_t index,
		Visitor&& visitor,
		typename Policy::address_type address)
	{
		if (index == 0)
			return variant_visit_invoke<R, IsVoid>::call(
				std::forward<Visitor>(visitor),
				Policy::template cast<T>(address));

		return variant_visit_dispatch<
			R,
			IsVoid,
			Policy,
			Visitor,
			Ts...
		>::apply(
			index - 1,
			std::forward<Visitor>(visitor),
			address);
	}
};

template<bool Valid, typename R, typename Policy, typename Visitor, typename... Ts>
struct variant_visit_entry
{
	static R apply(std::size_t, Visitor&&, typename Policy::address_type)
	{
		static_assert(
			Valid,
			"cepo::visit: the visitor must be callable for every alternative with the matching value category and the same return type (or void).");
	}
};

template<typename R, typename Policy, typename Visitor, typename... Ts>
struct variant_visit_entry<true, R, Policy, Visitor, Ts...>
{
	static R apply(
		std::size_t index,
		Visitor&& visitor,
		typename Policy::address_type address)
	{
		return variant_visit_dispatch<
			R,
			std::is_void<R>::value,
			Policy,
			Visitor,
			Ts...
		>::apply(index, std::forward<Visitor>(visitor), address);
	}
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_VISIT_TRAITS_HPP
