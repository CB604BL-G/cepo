//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_RESULT_SLOTS_HPP
#define CEPO_RESULT_SLOTS_HPP

#include "cepo/configs/namespace_macro.hpp"
#include "cepo/result/branch_base.hpp"
#include <type_traits>

CEPO_NAMESPACE_START;

template<typename T>
class result_value
	: private impl::result_branch_base<T>
{
private:
	static_assert(std::is_object<T>::value,
		"cepo::result_value: T must be an object type (no references/void/function)");

	static_assert(
		std::is_move_constructible<T>::value,
		"cepo::result_value: T must be move-constructible");

	static_assert(
		std::is_nothrow_destructible<T>::value,
		"cepo::result_value: T must have a nothrow destructor");
	
	using base_type = impl::result_branch_base<T>;

public:
	using impl::result_branch_base<T>::result_branch_base;

	using base_type::operator*;
	using base_type::is_exceptional;
	using base_type::get_exception;
};

template<>
class result_value<void>
	: private impl::result_branch_base<void>
{
private:
	using base_type = impl::result_branch_base<void>;

public:
	using impl::result_branch_base<void>::result_branch_base;

	using base_type::is_exceptional;
	using base_type::get_exception;
};

template<>
class result_value<const void>
	: private impl::result_branch_base<const void>
{
private:
	using base_type = impl::result_branch_base<const void>;

public:
	using impl::result_branch_base<const void>::result_branch_base;

	using base_type::is_exceptional;
	using base_type::get_exception;
};

template<>
class result_value<volatile void>
	: private impl::result_branch_base<volatile void>
{
private:
	using base_type = impl::result_branch_base<volatile void>;

public:
	using impl::result_branch_base<volatile void>::result_branch_base;

	using base_type::is_exceptional;
	using base_type::get_exception;
};

template<>
class result_value<const volatile void>
	: private impl::result_branch_base<const volatile void>
{
private:
	using base_type = impl::result_branch_base<const volatile void>;

public:
	using impl::result_branch_base<const volatile void>::result_branch_base;

	using base_type::is_exceptional;
	using base_type::get_exception;
};

template<typename E>
class result_error
	: private impl::result_branch_base<E>
{
private:
	static_assert(std::is_object<E>::value,
		"cepo::result_error: E must be an object type (no references/void/function)");

	static_assert(
		std::is_move_constructible<E>::value,
		"cepo::result_error: E must be move-constructible");

	static_assert(
		std::is_nothrow_destructible<E>::value,
		"cepo::result_error: E must have a nothrow destructor");
	
	using base_type = impl::result_branch_base<E>;

public:
	using impl::result_branch_base<E>::result_branch_base;

	using base_type::operator*;
	using base_type::is_exceptional;
	using base_type::get_exception;
};

CEPO_NAMESPACE_END;

#endif //CEPO_RESULT_SLOTS_HPP
