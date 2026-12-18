//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_ALTERNATIVE_HPP
#define CEPO_VARIANT_ALTERNATIVE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <cstddef>
#include <type_traits>

CEPO_NAMESPACE_START;

template<typename... Ts>
class variant;

CEPO_NAMESPACE_END;

CEPO_IMPL_NAMESPACE_START;

template<std::size_t I, typename... Ts>
struct variant_alternative_at
{
	static constexpr bool exists = false;
	using type = void;
};

template<typename T, typename... Ts>
struct variant_alternative_at<0, T, Ts...>
{
	static constexpr bool exists = true;
	using type = T;
};

template<std::size_t I, typename T, typename... Ts>
struct variant_alternative_at<I, T, Ts...>
	: variant_alternative_at<I - 1, Ts...>
{};

CEPO_IMPL_NAMESPACE_END;

CEPO_NAMESPACE_START;

template<typename T>
struct variant_size;

template<typename... Ts>
struct variant_size<variant<Ts...>>
	: std::integral_constant<std::size_t, sizeof...(Ts)>
{};

template<typename... Ts>
struct variant_size<const variant<Ts...>>
	: std::integral_constant<std::size_t, sizeof...(Ts)>
{};

template<typename... Ts>
struct variant_size<volatile variant<Ts...>>
	: std::integral_constant<std::size_t, sizeof...(Ts)>
{};

template<typename... Ts>
struct variant_size<const volatile variant<Ts...>>
	: std::integral_constant<std::size_t, sizeof...(Ts)>
{};

template<std::size_t I, typename T>
struct variant_alternative;

template<std::size_t I, typename... Ts>
struct variant_alternative<I, variant<Ts...>>
{
	static_assert(
		impl::variant_alternative_at<I, Ts...>::exists,
		"cepo::variant_alternative: index is out of range");

	using type = typename impl::variant_alternative_at<I, Ts...>::type;
};

template<std::size_t I, typename... Ts>
struct variant_alternative<I, const variant<Ts...>>
{
	using type = typename std::add_const<
		typename variant_alternative<I, variant<Ts...>>::type
	>::type;
};

template<std::size_t I, typename... Ts>
struct variant_alternative<I, volatile variant<Ts...>>
{
	using type = typename std::add_volatile<
		typename variant_alternative<I, variant<Ts...>>::type
	>::type;
};

template<std::size_t I, typename... Ts>
struct variant_alternative<I, const volatile variant<Ts...>>
{
	using type = typename std::add_cv<
		typename variant_alternative<I, variant<Ts...>>::type
	>::type;
};

CEPO_NAMESPACE_END;

#endif //CEPO_VARIANT_ALTERNATIVE_HPP
