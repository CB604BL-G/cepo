//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_CALLABLE_HAS_UNIQUE_CALL_OPERATOR_HPP
#define CEPO_CALLABLE_HAS_UNIQUE_CALL_OPERATOR_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/utility/void_t.hpp"

CEPO_IMPL_NAMESPACE_START;

template<typename F, typename = void>
struct has_unique_call_operator
{
	static constexpr bool value = false;
};

template<typename F>
struct has_unique_call_operator<
	F, void_t<decltype(&F::operator())>>
{
	static constexpr bool value = true;
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_CALLABLE_HAS_UNIQUE_CALL_OPERATOR_HPP
