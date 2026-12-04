//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_COPY_ASSIGNMENT_BASE_HPP
#define CEPO_VARIANT_COPY_ASSIGNMENT_BASE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/variant/move_assignment_base.hpp"
#include "cepo/variant/npos.hpp"
#include "cepo/variant/special_member_table.hpp"
#include "cepo/variant/traits.hpp"
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

template<variant_special_member_state state, typename... Ts>
class variant_copy_assignment_base;

#define CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_BASE(state, copy_assignment_operator)				\
template<typename... Ts>																	\
class variant_copy_assignment_base<state, Ts...>											\
	: private variant_move_assignment_base<													\
		variant_traits<Ts...>::move_assignment,												\
		Ts...>																				\
{																							\
private:																					\
	using base = variant_move_assignment_base<												\
		variant_traits<Ts...>::move_assignment,												\
		Ts...>;																				\
	using member_table = variant_special_member_table<Ts...>;								\
																							\
protected:																					\
	using base::get_address;																\
	using base::get_address_as;																\
	using base::set_index;																	\
																							\
public:																						\
	variant_copy_assignment_base() noexcept = default;										\
	variant_copy_assignment_base(const variant_copy_assignment_base&) noexcept = default;	\
	variant_copy_assignment_base(variant_copy_assignment_base&&) noexcept = default;		\
																							\
	copy_assignment_operator																\
																							\
	variant_copy_assignment_base& operator=(variant_copy_assignment_base&& other)			\
		noexcept(noexcept(base::operator=(std::move(other)))) = default;					\
																							\
	using base::is_valueless_by_exception;													\
	using base::index;																		\
																							\
	~variant_copy_assignment_base()															\
		noexcept(std::is_nothrow_destructible<base>::value) = default;						\
}

#define CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_NON_TRIVIAL										\
	variant_copy_assignment_base& operator=(const variant_copy_assignment_base& other)				\
		noexcept(																					\
			conjunction<																			\
				conjunction<																		\
					std::is_nothrow_copy_constructible<Ts>,											\
					std::is_nothrow_copy_assignable<Ts>,											\
					std::is_nothrow_destructible<Ts>												\
				>...																				\
			>::value)																				\
	{																								\
		if (																						\
			this == &other or																		\
			(is_valueless_by_exception() and other.is_valueless_by_exception()))					\
			return *this;																			\
		else if (not is_valueless_by_exception() and other.is_valueless_by_exception())				\
		{																							\
			member_table::destructors[index()](get_address());										\
			set_index(variant_npos);																\
			return *this;																			\
		}																							\
		else if (is_valueless_by_exception() and not other.is_valueless_by_exception())				\
		{																							\
			member_table::copy_constructors[other.index()](get_address(), other.get_address());		\
			set_index(other.index());																\
			return *this;																			\
		}																							\
		else if (not is_valueless_by_exception() and index() == other.index())						\
		{																							\
			member_table::copy_assignment_operators[index()](get_address(), other.get_address());	\
			return *this;																			\
		}																							\
		else if (not is_valueless_by_exception() and index() != other.index())						\
		{																							\
			member_table::destructors[index()](get_address());										\
			set_index(variant_npos);																\
			member_table::copy_constructors[other.index()](get_address(), other.get_address());		\
			set_index(other.index());																\
			return *this;																			\
		}																							\
																									\
		/*The code should not be able to execute up to this point*/									\
		return *this;																				\
	}

#define CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_TRIVIAL \
	variant_copy_assignment_base& operator=(const variant_copy_assignment_base&) noexcept = default;

#define CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_DELETED \
	variant_copy_assignment_base& operator=(const variant_copy_assignment_base&) = delete;

CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_BASE(
	variant_special_member_state::available,
	CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_NON_TRIVIAL);

CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_BASE(
	variant_special_member_state::trivially_available,
	CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_TRIVIAL);

CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_BASE(
	variant_special_member_state::unavailable,
	CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_DELETED);

#undef CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_NON_TRIVIAL
#undef CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_TRIVIAL
#undef CEPO_IMPL_VARIANT_COPY_ASSIGNMENT_OPERATOR_DELETED

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_COPY_ASSIGNMENT_BASE_HPP
