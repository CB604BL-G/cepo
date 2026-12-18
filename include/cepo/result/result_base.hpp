//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_RESULT_RESULT_BASE_HPP
#define CEPO_RESULT_RESULT_BASE_HPP

#include "cepo/callable/is_nothrow_callable.hpp"
#include "cepo/configs/namespace_macro.hpp"
#include "cepo/result/bad_result_unwrap.hpp"
#include "cepo/result/branches.hpp"
#include <exception>
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

template<typename T, typename E>
class result_base
{
private:
	union area_type
	{
		T value;
		E error;
		std::exception_ptr exception_ptr;
		
		area_type() noexcept {}
		~area_type() noexcept {}
	};

	enum class state_type : unsigned char
	{
		ok,
		error,
		exceptional
	};

	area_type area;
	state_type state;

	void destroy_self() noexcept
	{
		if (state == state_type::ok)
			area.value.~T();
		else if (state == state_type::error)
			area.error.~E();
		else if (state == state_type::exceptional)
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

	template<typename... Args>
	void construct_T(Args&&... args)
		noexcept(std::is_nothrow_constructible<T, Args...>::value)
	{
		new (&area.value) T(std::forward<Args>(args)...);
		state = state_type::ok;
	}

	template<typename... Args>
	void construct_E(Args&&... args)
		noexcept(std::is_nothrow_constructible<E, Args...>::value)
	{
		new (&area.error) E(std::forward<Args>(args)...);
		state = state_type::error;
	}

	template<typename... Args>
	void construct_exception_ptr(Args&&... args)
		noexcept(std::is_nothrow_constructible<std::exception_ptr, Args...>::value)
	{
		new (&area.exception_ptr) std::exception_ptr(std::forward<Args>(args)...);
		state = state_type::exceptional;
	}

protected:
	inline T& get_value_unchecked() noexcept { return area.value; }
	inline const T& get_value_unchecked() const noexcept { return area.value; }

	//const-only
	inline const E& get_error_unchecked() const noexcept { return area.error; }
	inline const std::exception_ptr& get_exceptional_unchecked() const noexcept { return area.exception_ptr; }

	template<typename Comparator>
	bool compare_with(Comparator cmp, const result_base& other) const
		noexcept(
			is_nothrow_callable<Comparator, const T&, const T&>::value and
			is_nothrow_callable<Comparator, const E&, const E&>::value)
	{
		if (state != other.state)
			return cmp(state, other.state);

		switch (state)
		{
			case state_type::ok:
				return cmp(area.value, other.area.value);

			case state_type::error:
				return cmp(area.error, other.area.error);

			case state_type::exceptional:
				return cmp(area.exception_ptr, other.area.exception_ptr);
		}

		//It is UB when this statement is executed
		return false;
	}

public:
	result_base(result_base&& other) noexcept:
		area(),
		state(state_type::exceptional)		//Default state
	{
		if (other.is_exceptional())
		{
			//Sharing exception instead of moving
			construct_exception_ptr(other.area.exception_ptr);
			return;
		}

		try
		{
			if (other.is_ok())
				construct_T(std::move(other.area.value));
			else
				construct_E(std::move(other.area.error));
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}

		//The original object remains unchanged,
		//and the stored value becomes valid but unspecified
	}

	result_base(result_value<T>&& value) noexcept:
		area(),
		state(state_type::exceptional)
	{
		if (value.is_exceptional())
		{
			construct_exception_ptr(value.get_exception());
			return;
		}

		try
		{
			construct_T(std::move(*value));
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}
	}

	result_base(result_error<E>&& error) noexcept:
		area(),
		state(state_type::exceptional)
	{
		if (error.is_exceptional())
		{
			construct_exception_ptr(error.get_exception());
			return;
		}

		try
		{
			construct_E(std::move(*error));
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}
	}

	template<typename Tp, typename Ep>
	typename std::enable_if<
		std::is_same<T, Tp>::value and
		std::is_same<E, Ep>::value and
		std::is_move_assignable<Tp>::value and
		std::is_move_assignable<Ep>::value,
		result_base&
	>::type
	operator=(result_base<Tp, Ep>&& other) noexcept
	{
		if (this == &other) return *this;

		if (state == other.state)
		{
			try
			{
				if (state == state_type::ok)
					area.value = std::move(other.area.value);
				else if (state == state_type::error)
					area.error = std::move(other.area.error);
				else
					area.exception_ptr = other.area.exception_ptr;
			}
			catch(...)
			{
				destroy_self();
				construct_exception_ptr(std::current_exception());
			}
		}
		else
		{
			destroy_self();
			try
			{
				if (other.state == state_type::ok)
					construct_T(std::move(other.area.value));
				else if (other.state == state_type::error)
					construct_E(std::move(other.area.error));
				else
					construct_exception_ptr(other.area.exception_ptr);
			}
			catch (...)
			{
				construct_exception_ptr(std::current_exception());
			}
		}

		return *this;
	}

	~result_base() noexcept
	{
		destroy_self();
	}

	bool is_ok() const noexcept { return state == state_type::ok; }
	bool is_error() const noexcept { return state == state_type::error; }
	bool is_exceptional() const noexcept { return state == state_type::exceptional; }

	//Noexcept, but get in non-exceptional state then rethrow it is UB
	std::exception_ptr get_exception() const noexcept
	{	
		return is_exceptional()
			? area.exception_ptr
			: std::exception_ptr{nullptr};
	}

	T& unwrap_value()
	{
		if (is_error())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_value_in_error_state);
		else if (is_exceptional())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_in_exceptional_state);
		return area.value;
	}
	
	const T& unwrap_value() const
	{
		if (is_error())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_value_in_error_state);
		else if (is_exceptional())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_in_exceptional_state);
		return area.value;
	}

	const E& unwrap_error() const
	{
		if (is_ok())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_error_in_ok_state);
		else if (is_exceptional())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_in_exceptional_state);
		return area.error;
	}

	result_base() = delete;
	result_base(const result_base&) = delete;
	result_base& operator=(const result_base&) = delete;
};

template<typename Void, typename E>
class result_base_void
{
private:
	union area_type
	{
		//No need to save void type anymore
		E error;
		std::exception_ptr exception_ptr;
		
		area_type() noexcept {};
		~area_type() noexcept {};
	};

	enum class state_type : unsigned char
	{
		ok,
		error,
		exceptional
	};

	area_type area;
	state_type state;

	void destroy_self() noexcept
	{
		//No need to destruct void
		if (state == state_type::error)
			area.error.~E();
		else if (state == state_type::exceptional)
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

	template<typename... Args>
	void construct_E(Args&&... args)
		noexcept(std::is_nothrow_constructible<E, Args...>::value)
	{
		new (&area.error) E(std::forward<Args>(args)...);
		state = state_type::error;
	}

	template<typename... Args>
	void construct_exception_ptr(Args&&... args)
		noexcept(std::is_nothrow_constructible<std::exception_ptr, Args...>::value)
	{
		new (&area.exception_ptr) std::exception_ptr(std::forward<Args>(args)...);
		state = state_type::exceptional;
	}

protected:
	inline const E& get_error_unchecked() const noexcept { return area.error; }
	inline const std::exception_ptr& get_exceptional_unchecked() const noexcept { return area.exception_ptr; }
	
	template<typename Comparator>
	bool compare_with(Comparator cmp, const result_base_void& other) const
		noexcept(is_nothrow_callable<Comparator, const E&, const E&>::value)
	{
		if (state != other.state)
			return cmp(state, other.state);

		switch (state)
		{
			case state_type::ok:
				return cmp(state, other.state);

			case state_type::error:
				return cmp(area.error, other.area.error);

			case state_type::exceptional:
				return cmp(area.exception_ptr, other.area.exception_ptr);
		}

		return false;
	}
	
public:
	result_base_void(result_base_void&& other) noexcept:
		area(),
		state(state_type::exceptional)
	{
		if (other.is_exceptional())
		{
			//Sharing exception instead of moving
			construct_exception_ptr(other.area.exception_ptr);
			return;
		}
		else if (other.is_ok())
		{
			state = state_type::ok;
			return;
		}

		try
		{
			construct_E(std::move(other.area.error));
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}
	}

	//There is NO data member in result_value_type when std::is_void<Void>::value is true
	result_base_void(result_value<Void>&&) noexcept:
		area(),
		state(state_type::ok)
	{}

	result_base_void(result_error<E>&& error) noexcept:
		area(),
		state(state_type::exceptional)
	{
		if (error.is_exceptional())
		{
			construct_exception_ptr(error.get_exception());
			return;
		}

		try
		{
			construct_E(std::move(*error));
		}
		catch (...)
		{
			construct_exception_ptr(std::current_exception());
		}
	}

	template<typename Vp, typename Ep>
	typename std::enable_if<
		std::is_same<Void, Vp>::value and
		std::is_same<E, Ep>::value and
		std::is_move_assignable<Ep>::value,
		result_base_void&
	>::type
	operator=(result_base_void<Vp, Ep>&& other) noexcept
	{
		if (this == &other) return *this;

		if (state == other.state)
		{
			try
			{
				//ok has no payload of its own to assign
				if (state == state_type::error)
					area.error = std::move(other.area.error);
				else if (state == state_type::exceptional)
					area.exception_ptr = other.area.exception_ptr;
			}
			catch(...)
			{
				destroy_self();
				construct_exception_ptr(std::current_exception());
			}
		}
		else
		{
			destroy_self();
			try
			{
				if (other.state == state_type::error)
					construct_E(std::move(other.area.error));
				else if (other.state == state_type::exceptional)
					construct_exception_ptr(other.area.exception_ptr);
				else
					state = state_type::ok;
			}
			catch (...)
			{
				construct_exception_ptr(std::current_exception());
			}
		}

		return *this;
	}

	~result_base_void() noexcept
	{
		destroy_self();
	}

	bool is_ok() const noexcept { return state == state_type::ok; }
	bool is_error() const noexcept { return state == state_type::error; }
	bool is_exceptional() const noexcept { return state == state_type::exceptional; }

	std::exception_ptr get_exception() const noexcept
	{
		return is_exceptional()
			? area.exception_ptr
			: std::exception_ptr{nullptr};
	}

	const E& unwrap_error() const
	{
		if (is_ok())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_error_in_ok_state);
		else if (is_exceptional())
			throw bad_result_unwrap(bad_result_unwrap_reason::unwrap_in_exceptional_state);
		return area.error;
	}
	
	result_base_void() = delete;
	result_base_void(const result_base_void&) = delete;
	result_base_void& operator=(const result_base_void&) = delete;
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_RESULT_RESULT_BASE_HPP
