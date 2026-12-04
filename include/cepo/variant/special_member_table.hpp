//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_VARIANT_SPECIAL_MEMBER_TABLE_HPP
#define CEPO_VARIANT_SPECIAL_MEMBER_TABLE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <new>							// IWYU pragma: keep
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

using variant_copy_constructor_type = void(*)(void*, const void*);
using variant_move_constructor_type = void(*)(void*, void*);
using variant_copy_assignment_operator_type = void(*)(void*, const void*);
using variant_move_assignment_operator_type = void(*)(void*, void*);
using variant_destructor_type = void(*)(void*);

template<typename... Ts>
struct variant_special_member_table
{
private:
	template<typename T>
	static typename std::enable_if<
		std::is_copy_constructible<typename std::remove_cv<T>::type>::value
	>::type gen_copy_constructor(void* p1, const void* p2)
		noexcept(std::is_nothrow_copy_constructible<typename std::remove_cv<T>::type>::value)
	{
		using type = typename std::remove_cv<T>::type;
		new (p1) type(*static_cast<const T*>(p2));
	}

	template<typename T>
	static typename std::enable_if<
		not std::is_copy_constructible<typename std::remove_cv<T>::type>::value
	>::type gen_copy_constructor(void*, const void*) noexcept {}
	
	template<typename T>
	static typename std::enable_if<
		std::is_move_constructible<typename std::remove_cv<T>::type>::value
	>::type gen_move_constructor(void* p1, void* p2)
		noexcept(std::is_nothrow_move_constructible<typename std::remove_cv<T>::type>::value)
	{
		using type = typename std::remove_cv<T>::type;
		new (p1) type(std::move(*static_cast<T*>(p2)));
	}

	template<typename T>
	static typename std::enable_if<
		not std::is_move_constructible<typename std::remove_cv<T>::type>::value
	>::type gen_move_constructor(void*, void*) noexcept {}

	template<typename T>
	static typename std::enable_if<
		std::is_copy_assignable<T>::value
	>::type gen_copy_assignment_operator(void* p1, const void* p2)
		noexcept(std::is_nothrow_copy_assignable<T>::value)
	{
		*static_cast<T*>(p1) = *static_cast<const T*>(p2);
	}

	template<typename T>
	static typename std::enable_if<
		not std::is_copy_assignable<T>::value
	>::type gen_copy_assignment_operator(void*, const void*) noexcept {}
	
	template<typename T>
	static typename std::enable_if<
		std::is_move_assignable<T>::value
	>::type gen_move_assignment_operator(void* p1, void* p2)
		noexcept(std::is_nothrow_move_assignable<T>::value)
	{
		*static_cast<T*>(p1) = std::move(*static_cast<T*>(p2));
	}

	template<typename T>
	static typename std::enable_if<
		not std::is_move_assignable<T>::value
	>::type gen_move_assignment_operator(void*, void*) noexcept {}
	
	template<typename T>
	static void gen_destructor(void* ptr)
		noexcept(std::is_nothrow_destructible<T>::value)
	{
		using type = typename std::remove_cv<T>::type;
		static_cast<T*>(ptr)->~type();
	}

public:
	static constexpr variant_copy_constructor_type copy_constructors[sizeof...(Ts)] =
		{gen_copy_constructor<Ts>...};
	
	static constexpr variant_move_constructor_type move_constructors[sizeof...(Ts)] =
		{gen_move_constructor<Ts>...};
	
	static constexpr variant_copy_assignment_operator_type
	copy_assignment_operators[sizeof...(Ts)] = {gen_copy_assignment_operator<Ts>...};
	
	static constexpr variant_move_assignment_operator_type
	move_assignment_operators[sizeof...(Ts)] = {gen_move_assignment_operator<Ts>...};
	
	static constexpr variant_destructor_type destructors[sizeof...(Ts)] =
		{gen_destructor<Ts>...};
};

#if not defined(__cpp_inline_variables)

template<typename... Ts>
constexpr variant_copy_constructor_type variant_special_member_table<Ts...>::copy_constructors[sizeof...(Ts)];

template<typename... Ts>
constexpr variant_move_constructor_type variant_special_member_table<Ts...>::move_constructors[sizeof...(Ts)];

template<typename... Ts>
constexpr variant_copy_assignment_operator_type variant_special_member_table<Ts...>::copy_assignment_operators[sizeof...(Ts)];

template<typename... Ts>
constexpr variant_move_assignment_operator_type variant_special_member_table<Ts...>::move_assignment_operators[sizeof...(Ts)];

template<typename... Ts>
constexpr variant_destructor_type variant_special_member_table<Ts...>::destructors[sizeof...(Ts)];

#endif //not defined(__cpp_inline_variables)

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_VARIANT_SPECIAL_MEMBER_TABLE_HPP
