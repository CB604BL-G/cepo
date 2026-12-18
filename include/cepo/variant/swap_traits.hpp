//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_SWAP_TRAITS_HPP
#define CEPO_VARIANT_SWAP_TRAITS_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include <cstddef>
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

using std::swap;

template<typename T>
struct variant_swap_probe
{
private:
	template<typename U>
	static auto test(int) -> decltype(
		swap(std::declval<U&>(), std::declval<U&>()),
		std::true_type{});

	template<typename>
	static std::false_type test(...);

public:
	static constexpr bool is_swappable = decltype(test<T>(0))::value;
};

template<typename T, bool Swappable = variant_swap_probe<T>::is_swappable>
struct variant_swap_nothrow_probe
	: std::false_type
{};

template<typename T>
struct variant_swap_nothrow_probe<T, true>
	: std::integral_constant<
		bool,
		noexcept(swap(std::declval<T&>(), std::declval<T&>()))
	>
{};

template<typename T>
struct variant_is_swappable
	: std::integral_constant<bool, variant_swap_probe<T>::is_swappable>
{};

template<typename T>
struct variant_is_nothrow_swappable
	: std::integral_constant<bool, variant_swap_nothrow_probe<T>::value>
{};

template<typename... Ts>
struct variant_swap_traits
{
	static constexpr bool swappable =
		conjunction<
			std::is_move_constructible<Ts>...,
			variant_is_swappable<Ts>...
		>::value;

	static constexpr bool nothrow =
		conjunction<
			std::is_nothrow_move_constructible<Ts>...,
			variant_is_nothrow_swappable<Ts>...,
			std::is_nothrow_destructible<Ts>...
		>::value;
};

template<bool Swappable, bool Nothrow, typename... Ts>
struct variant_swap_call;

template<bool Nothrow, typename... Ts>
struct variant_swap_call<false, Nothrow, Ts...>
{
	static void apply(std::size_t, void*, void*) noexcept
	{
	}
};

template<bool Nothrow>
struct variant_swap_call<true, Nothrow>
{
	static void apply(std::size_t, void*, void*) noexcept
	{
	}
};

template<bool Nothrow, typename T, typename... Ts>
struct variant_swap_call<true, Nothrow, T, Ts...>
{
	static void apply(std::size_t index, void* lhs, void* rhs)
		noexcept(Nothrow)
	{
		if (index == 0)
		{
			using std::swap;
			swap(*static_cast<T*>(lhs), *static_cast<T*>(rhs));
		}
		else
		{
			variant_swap_call<true, Nothrow, Ts...>::apply(
				index - 1, lhs, rhs);
		}
	}
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_SWAP_TRAITS_HPP
