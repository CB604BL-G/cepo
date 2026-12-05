//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_BEST_MATCH_HPP
#define CEPO_VARIANT_BEST_MATCH_HPP

#include "cepo/callable/call_result.hpp"
#include "cepo/configs/namespace_macro.hpp"
#include "cepo/variant/npos.hpp"
#include <cstddef>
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

template<typename T, std::size_t I>
struct variant_type_index_template
{
	using type = T;
	static constexpr std::size_t index = I;
};

template<typename A, typename... Ts>
struct variant_overloads;

template<typename A, bool usable, std::size_t I, typename T, typename... Ts>
struct variant_overloads_select;

template<typename A, std::size_t I, typename... Ts>
struct variant_overloads_helper;

template<typename A, std::size_t I, typename T, typename... Ts>
struct variant_overloads_select<A, true, I, T, Ts...>
	: variant_overloads_helper<A, I, Ts...>
{
	using variant_overloads_helper<A, I, Ts...>::operator();
	variant_type_index_template<T, I> operator()(T);
};

template<typename A, std::size_t I, typename T, typename... Ts>
struct variant_overloads_select<A, false, I, T, Ts...>
	: variant_overloads_helper<A, I, Ts...>
{};

template<typename A, std::size_t I>
struct variant_overloads_helper<A, I>
{
	variant_type_index_template<void, variant_npos> operator()(void);
};

template<typename A, std::size_t I, typename T, typename... Ts>
struct variant_overloads_helper<A, I, T, Ts...>
	: variant_overloads_select<
		A,
		not variant_is_narrowing_or_invalid<A, T>::value,
		I + 1, T,
		Ts...>
{};

template<typename A>
struct variant_overloads<A>
{
	variant_type_index_template<void, variant_npos> operator()(void);
};

template<typename A, typename T, typename... Ts>
struct variant_overloads<A, T, Ts...>
	: variant_overloads_select<
		A,
		not variant_is_narrowing_or_invalid<A, T>::value,
		0, T,
		Ts...>
{};

template<typename D, typename... Ts>
struct best_match
	: ::cepo::call_result<
		variant_overloads<D, Ts...>, D>
{};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_BEST_MATCH_HPP
