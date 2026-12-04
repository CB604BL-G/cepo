//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_MOVE_CONSTRUCTION_BASE_HPP
#define CEPO_VARIANT_MOVE_CONSTRUCTION_BASE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/variant/copy_assignment_base.hpp"
#include "cepo/variant/special_member_table.hpp"
#include "cepo/variant/traits.hpp"
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

template<variant_special_member_state state, typename... Ts>
class variant_move_construction_base;

#define CEPO_IMPL_VARIANT_MOVE_CONSTRUCTION_BASE(state, move_constructor)						\
template<typename... Ts>																		\
class variant_move_construction_base<state, Ts...>												\
	: variant_copy_assignment_base<																\
		variant_traits<Ts...>::copy_assignment,													\
		Ts...>																					\
{																								\
private:																						\
	using base = variant_copy_assignment_base<													\
		variant_traits<Ts...>::copy_assignment,													\
		Ts...>;																					\
	using member_table = variant_special_member_table<Ts...>;									\
																								\
protected:																						\
	using base::get_address;																	\
	using base::get_address_as;																	\
	using base::set_index;																		\
																								\
public:																							\
	variant_move_construction_base() noexcept = default;										\
	variant_move_construction_base(const variant_move_construction_base&) noexcept = default;	\
																								\
	move_constructor																			\
																								\
	variant_move_construction_base& operator=(const variant_move_construction_base& other)		\
		noexcept(noexcept(base::operator=(other))) = default;									\
	variant_move_construction_base& operator=(variant_move_construction_base&& other)			\
		noexcept(noexcept(base::operator=(std::move(other)))) = default;						\
																								\
	using base::is_valueless_by_exception;														\
	using base::index;																			\
																								\
	~variant_move_construction_base()															\
		noexcept(std::is_nothrow_destructible<base>::value) = default;							\
}

#define CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_NON_TRIVIAL											\
	variant_move_construction_base(variant_move_construction_base&& other)						\
		noexcept(conjunction<std::is_nothrow_move_constructible<Ts>...>::value)					\
	{																							\
		if (other.is_valueless_by_exception())													\
			/*index is already npos in the destruction_base*/									\
			return;																				\
		else																					\
		{																						\
			member_table::move_constructors[other.index()](get_address(), other.get_address());	\
			set_index(other.index());															\
		}																						\
	}

#define CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_TRIVIAL \
	variant_move_construction_base(variant_move_construction_base&&) noexcept = default;

#define CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_DELETED \
	variant_move_construction_base(variant_move_construction_base&&) = delete;

CEPO_IMPL_VARIANT_MOVE_CONSTRUCTION_BASE(
	variant_special_member_state::available,
	CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_NON_TRIVIAL);

CEPO_IMPL_VARIANT_MOVE_CONSTRUCTION_BASE(
	variant_special_member_state::trivially_available,
	CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_TRIVIAL);

CEPO_IMPL_VARIANT_MOVE_CONSTRUCTION_BASE(
	variant_special_member_state::unavailable,
	CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_DELETED);

#undef CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_NON_TRIVIAL
#undef CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_TRIVIAL
#undef CEPO_IMPL_VARIANT_MOVE_CONSTRUCTOR_DELETED

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_MOVE_CONSTRUCTION_BASE_HPP
