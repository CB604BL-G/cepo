//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_CALLABLE_T_TAGS_HPP
#define CEPO_CALLABLE_T_TAGS_HPP

#include "cepo/configs/namespace_macro.hpp"

CEPO_IMPL_NAMESPACE_START;

struct is_not_class_type{};
struct is_class_type{};
struct is_not_with_a_unique_call_operator{};
struct is_with_a_unique_call_operator{};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_CALLABLE_T_TAGS_HPP
