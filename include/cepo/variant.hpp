//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_HPP
#define CEPO_VARIANT_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/type_traits/conjunction.hpp"
#include "cepo/variant/traits.hpp"
#include <cstddef>
#include <type_traits>

CEPO_NAMESPACE_START;

//CEPO deviates from [variant.assign] for the copy assignment operator.
//In the index() != rhs.index() branch, when the alternative held by rhs
//may throw when copy constructed and may not throw when move constructed
//(!is_nothrow_copy_constructible<Tj> && is_nothrow_move_constructible<Tj>)
//the standard falls back to this->operator=(variant(rhs)): a temporary
//variant is copy constructed, then move assigned into *this, so a throwing
//copy constructor leaves *this untouched.
//CEPO does not take that fallback; it stays in the preceding branch and
//copies in place instead, equivalent to
//this->emplace<j>(*std::get_if<j>(std::addressof(rhs))).
//A copy assignment therefore never needs a move constructor or a move
//assignment operator of any alternative. When that copy constructor throws,
//the alternative *this holds is destroyed first and *this becomes
//valueless_by_exception instead of untouched.
//The index() == rhs.index() branch is unchanged: the alternative is copy
//assigned in place.

//Naming: the standard provides valueless_by_exception() on variant, CEPO
//names that query is_valueless_by_exception(): predicates carry the is_
//prefix throughout, as is_trivially_* and the other traits do. The
//valueless_by_exception above names the state itself, not a member function.
template<typename... Ts>
class variant
{
	static_assert(
		sizeof...(Ts) > 0,
		"cepo::variant: variant must consist of at least one alternative.");

	static_assert(
		conjunction<std::is_destructible<Ts>...>::value,
		"cepo::variant: vatiant can not have a type is not destructible as an alternative.");

private:
	using variant_traits = impl::variant_traits<Ts...>;

public:
	template<std::enable_if<variant_traits::default_constructible, bool> = true>
	constexpr variant() noexcept(variant_traits::nothrow_default_constructible);
};

CEPO_NAMESPACE_END;

#endif //CEPO_VARIANT_HPP
