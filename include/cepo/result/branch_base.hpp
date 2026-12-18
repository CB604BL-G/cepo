//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_RESULT_SLOT_BASE_HPP
#define CEPO_RESULT_SLOT_BASE_HPP

#include "cepo/configs/namespace_macro.hpp"
#include <exception>
#include <new>											// IWYU pragma: keep
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

template<typename T>
class result_branch_base
{
private:
	//Need an uninitialized area
	union area_type
	{
		T storage;
		std::exception_ptr exception_ptr;
		
		area_type() noexcept {}
		~area_type() noexcept {}
	};

	area_type area;
	bool is_in_exceptional_state;

	template<typename... Args>
	void construct_T(Args&&... args)
		noexcept(std::is_nothrow_constructible<T, Args...>::value)
	{
		new (&area.storage) T(std::forward<Args>(args)...);
		is_in_exceptional_state = false;
	}

	template<typename... Args>
	void construct_exception_ptr(Args&&... args)
		noexcept(std::is_nothrow_constructible<std::exception_ptr, Args...>::value)
	{
		new (&area.exception_ptr) std::exception_ptr(std::forward<Args>(args)...);
		is_in_exceptional_state = true;
	}

	void destroy_self() noexcept
	{
		if (not is_in_exceptional_state)
			area.storage.~T();
		else
		{
			using exception_ptr_type = std::exception_ptr;
			area.exception_ptr.~exception_ptr_type();
		}
		//Keep current state
	}

	void destroy_to_useless() noexcept
	{
		destroy_self();
		//Constructing the null pointer keeps the invariant "exceptional implies
		//an exception_ptr is alive" true at every point, not only after the next
		//construction fills the storage.
		construct_exception_ptr(nullptr);
	}

public:
	template<
		typename... Args,
		typename std::enable_if<
			std::is_constructible<T, Args...>::value,
			int
		>::type = 0>
	explicit result_branch_base(Args&&... args) noexcept:
		area(),
		is_in_exceptional_state(true)
	{
		try
		{
			construct_T(std::forward<Args>(args)...);
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}
	}

	result_branch_base(result_branch_base&& other) noexcept:
		area(),
		is_in_exceptional_state(true)
	{
		if (other.is_in_exceptional_state)
		{
			//Sharing exception instead of moving
			construct_exception_ptr(other.area.exception_ptr);
			return;
		}
		
		try
		{
			construct_T(std::move(other.area.storage));
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}

		//The original object remains unchanged,
		//and the stored value becomes valid but unspecified
	}

	result_branch_base& operator=(result_branch_base&& other) noexcept
	{
		if (this == &other) return *this;

		destroy_to_useless();
		if (other.is_in_exceptional_state)
		{
			construct_exception_ptr(other.area.exception_ptr);
			return *this;
		}

		try
		{
			construct_T(std::move(other.area.storage));
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}
		
		return *this;
	}

	//Unchecked: dereferencing an exceptional branch reads the dead member
	//of the union, which is undefined behavior. Check is_exceptional()
	//first; cepo::result::unwrap_value is the checked path.
	T& operator*() noexcept
	{
		return area.storage;
	}

	const T& operator*() const noexcept
	{
		return area.storage;
	}

	bool is_exceptional() const noexcept
	{
		return is_in_exceptional_state;
	}

	std::exception_ptr get_exception() const noexcept
	{
		return is_exceptional()
			? area.exception_ptr
			: std::exception_ptr{nullptr};
	}

	~result_branch_base() noexcept
	{
		destroy_self();
	}
	
	result_branch_base(const result_branch_base&) = delete;
	result_branch_base& operator=(const result_branch_base&) = delete;
};

template<>
class result_branch_base<void>
{
public:
	explicit result_branch_base() noexcept = default;
	result_branch_base(result_branch_base&&) noexcept = default;
	result_branch_base& operator=(result_branch_base&&) noexcept = default;
	~result_branch_base() noexcept = default;

	bool is_exceptional() const noexcept { return false; }
	std::exception_ptr get_exception() const noexcept { return std::exception_ptr{nullptr}; }

	result_branch_base(const result_branch_base&) = delete;
	result_branch_base& operator=(const result_branch_base&) = delete;
};

template<>
class result_branch_base<const void>
{
public:
	explicit result_branch_base() noexcept = default;
	result_branch_base(result_branch_base&&) noexcept = default;
	result_branch_base& operator=(result_branch_base&&) noexcept = default;
	~result_branch_base() noexcept = default;

	bool is_exceptional() const noexcept { return false; }
	std::exception_ptr get_exception() const noexcept { return std::exception_ptr{nullptr}; }

	result_branch_base(const result_branch_base&) = delete;
	result_branch_base& operator=(const result_branch_base&) = delete;
};

template<>
class result_branch_base<volatile void>
{
public:
	explicit result_branch_base() noexcept = default;
	result_branch_base(result_branch_base&&) noexcept = default;
	result_branch_base& operator=(result_branch_base&&) noexcept = default;
	~result_branch_base() noexcept = default;

	bool is_exceptional() const noexcept { return false; }
	std::exception_ptr get_exception() const noexcept { return std::exception_ptr{nullptr}; }

	result_branch_base(const result_branch_base&) = delete;
	result_branch_base& operator=(const result_branch_base&) = delete;
};

template<>
class result_branch_base<const volatile void>
{
public:
	explicit result_branch_base() noexcept = default;
	result_branch_base(result_branch_base&&) noexcept = default;
	result_branch_base& operator=(result_branch_base&&) noexcept = default;
	~result_branch_base() noexcept = default;

	bool is_exceptional() const noexcept { return false; }
	std::exception_ptr get_exception() const noexcept { return std::exception_ptr{nullptr}; }

	result_branch_base(const result_branch_base&) = delete;
	result_branch_base& operator=(const result_branch_base&) = delete;
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_RESULT_SLOT_BASE_HPP
