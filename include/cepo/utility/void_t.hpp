//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_UTILITY_VOID_T_HPP
#define CEPO_UTILITY_VOID_T_HPP

#include "cepo/configs/namespace_macro.hpp"

CEPO_IMPL_NAMESPACE_START;

//The indirection is what makes the arguments get substituted. An alias
//template whose parameters are unused, such as
//template<typename...> using void_t = void;, takes part in substitution
//only through the CWG 1558 resolution, and compilers that predate it are
//free to skip substituting them, so a probe built on the alias cannot
//rely on the substitution failure. Do not flatten it back.
template<typename...>
struct void_t_struct
{
	using type = void;
};

CEPO_IMPL_NAMESPACE_END;

CEPO_NAMESPACE_START;

template<typename... Ts>
using void_t = typename impl::void_t_struct<Ts...>::type;

CEPO_NAMESPACE_END;

#endif //CEPO_UTILITY_VOID_T_HPP
