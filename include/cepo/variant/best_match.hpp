//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_BEST_MATCH_HPP
#define CEPO_VARIANT_BEST_MATCH_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

template<typename From, typename To>
struct variant_is_narrowing_or_invalid
{
private:
	template<typename T>
	static void conversion(const T(&)[1]);
	
	template<typename F, typename T>
	static auto test(int) ->
		decltype(
			conversion<T>(
				{std::forward<F>(std::declval<F>())}),
			std::false_type{});

	template<typename, typename>
	static std::true_type test(...);

public:
	static constexpr bool value = decltype(test<From, To>(1))::value;
};

template<typename A, typename... Ts>
struct variant_overloads;

template<typename A, bool usable, typename T, typename... Ts>
struct variant_overloads_select;

template<typename A, typename T, typename... Ts>
struct variant_overloads_select<A, true, T, Ts...>
	: variant_overloads<A, Ts...>
{
	using variant_overloads<A, Ts...>::operator();
	T operator()(T);
};

template<typename A, typename T, typename... Ts>
struct variant_overloads_select<A, false, T, Ts...>
	: variant_overloads<A, Ts...>
{};

template<typename A>
struct variant_overloads<A>
{
	void operator()(void);
};

template<typename A, typename T, typename... Ts>
struct variant_overloads<A, T, Ts...>
	: variant_overloads_select<
		A,
		not variant_is_narrowing_or_invalid<A, T>::value,
		T,
		Ts...>
{};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_BEST_MATCH_HPP
