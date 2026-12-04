//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_TRAITS_HPP
#define CEPO_VARIANT_TRAITS_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include <type_traits>

CEPO_IMPL_NAMESPACE_START;

enum class variant_special_member_state
{
	trivially_available,
	available,
	unavailable
};

template<
	typename T,
	template<typename>
	class AvailableTrait,
	template<typename>
	class TriviallyAvailableTrait,
	bool is_available = AvailableTrait<T>::value,
	bool is_trivially_available = TriviallyAvailableTrait<T>::value>
struct variant_special_member_traits;

template<
	typename T,
	template<typename>
	class A,
	template<typename>
	class TA,
	bool is_trivially_available>
struct variant_special_member_traits<T, A, TA, false, is_trivially_available>
{
	static constexpr variant_special_member_state state =
		variant_special_member_state::unavailable;
};

template<
	typename T,
	template<typename>
	class A,
	template<typename>
	class TA>
struct variant_special_member_traits<T, A, TA, true, false>
{
	static constexpr variant_special_member_state state =
		variant_special_member_state::available;
};

template<
	typename T,
	template<typename>
	class A,
	template<typename>
	class TA>
struct variant_special_member_traits<T, A, TA, true, true>
{
	static constexpr variant_special_member_state state =
		variant_special_member_state::trivially_available;
};

template<variant_special_member_state L, variant_special_member_state R>
struct variant_choose_from_2_states;

template<>
struct variant_choose_from_2_states<
	variant_special_member_state::unavailable,
	variant_special_member_state::unavailable>
{
	static constexpr variant_special_member_state state =
		variant_special_member_state::unavailable;
};

template<variant_special_member_state s>
struct variant_choose_from_2_states<
	variant_special_member_state::unavailable, s>
	: variant_choose_from_2_states<
		variant_special_member_state::unavailable,
		variant_special_member_state::unavailable>
{};

template<variant_special_member_state s>
struct variant_choose_from_2_states<
	s, variant_special_member_state::unavailable>
	: variant_choose_from_2_states<
		variant_special_member_state::unavailable, s>
{};

template<>
struct variant_choose_from_2_states<
	variant_special_member_state::available,
	variant_special_member_state::available>
{
	static constexpr variant_special_member_state state =
		variant_special_member_state::available;
};

template<>
struct variant_choose_from_2_states<
	variant_special_member_state::available,
	variant_special_member_state::trivially_available>
	: variant_choose_from_2_states<
		variant_special_member_state::available,
		variant_special_member_state::available>
{};

template<>
struct variant_choose_from_2_states<
	variant_special_member_state::trivially_available,
	 variant_special_member_state::available>
	: variant_choose_from_2_states<
		variant_special_member_state::available,
		variant_special_member_state::available>
{};

template<>
struct variant_choose_from_2_states<
	variant_special_member_state::trivially_available,
	variant_special_member_state::trivially_available>
{
	static constexpr variant_special_member_state state =
		variant_special_member_state::trivially_available;
};

template<variant_special_member_state... states>
struct variant_all_states;

template<variant_special_member_state s, variant_special_member_state... ss>
struct variant_all_states<s, ss...>
{
	static constexpr variant_special_member_state state =
	variant_choose_from_2_states<s, variant_all_states<ss...>::state>::state;
};

template<variant_special_member_state s>
struct variant_all_states<s>
{
	static constexpr variant_special_member_state state = s;
};

template<typename T0, typename... Ts>
struct variant_traits
{
private:
	template<
		template<typename>
		class A,
		template<typename>
		class TA,
		typename... Tps>
	struct all_states
	{
		static constexpr variant_special_member_state state =
			variant_all_states<
				variant_special_member_traits<
					Tps, A, TA
				>::state...
			>::state;
	};

	
	template<typename X>
	struct copy_assignment_trait
		: conjunction<
			std::is_copy_constructible<X>,
			std::is_copy_assignable<X>>
	{};

	template<typename X>
	struct copy_trivial_assignment_trait
		: conjunction<
			std::is_trivially_copy_constructible<X>,
			std::is_trivially_copy_assignable<X>,
			std::is_trivially_destructible<X>>
	{};

	
	template<typename X>
	struct move_assignment_trait
		: conjunction<
			std::is_move_constructible<X>,
			std::is_move_assignable<X>>
	{};

	template<typename X>
	struct move_trivial_assignment_trait
		: conjunction<
			std::is_trivially_move_constructible<X>,
			std::is_trivially_move_assignable<X>,
			std::is_trivially_destructible<X>>
	{};

public:
	using first_type = T0;

	static constexpr variant_special_member_state copy_construction =
		variant_all_states<
			variant_special_member_traits<
				T0,
				std::is_copy_constructible,
				std::is_trivially_copy_constructible>::state,
				variant_special_member_traits<
				Ts,
				std::is_copy_constructible,
				std::is_trivially_copy_constructible>::state...
		>::state;

	static constexpr variant_special_member_state move_construction =
		variant_all_states<
			variant_special_member_traits<
				T0,
				std::is_move_constructible,
				std::is_trivially_move_constructible>::state,
				variant_special_member_traits<
				Ts,
				std::is_move_constructible,
				std::is_trivially_move_constructible>::state...
		>::state;

	static constexpr variant_special_member_state copy_assignment =
		all_states<
			copy_assignment_trait, copy_trivial_assignment_trait, T0, Ts...
		>::state;

	static constexpr variant_special_member_state move_assignment =
		all_states<
			move_assignment_trait, move_trivial_assignment_trait, T0, Ts...
		>::state;
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_TRAITS_HPP
