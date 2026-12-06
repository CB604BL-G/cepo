//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_RESULT_BASE_VOID_HELPER_HPP
#define CEPO_RESULT_BASE_VOID_HELPER_HPP

#include "cepo/callable/call_result.hpp"
#include "cepo/callable/is_callable.hpp"
#include "cepo/callable/is_nothrow_callable.hpp"
#include "cepo/configs/namespace_macro.hpp"
#include "cepo/macros/nodiscard.hpp"
#include "cepo/result/result_base.hpp"
#include "cepo/result/when_error.hpp"
#include <type_traits>
#include <utility>

CEPO_IMPL_NAMESPACE_START;

template<typename Void, typename E>
class result_base_void_helper
	: private result_base_void<Void, E>
{
private:
	using base_type = result_base_void<Void, E>;

protected:
	using base_type::compare_with;
	
	template<typename Comparator>
	bool compare_with(Comparator cmp, const result_base_void_helper& other) const
		noexcept(noexcept(base_type::compare_with(cmp, other)))
	{
		return base_type::compare_with(cmp, other);
	}

public:
	result_base_void_helper(result_base_void_helper&&) noexcept = default;
	result_base_void_helper& operator=(result_base_void_helper&&) noexcept = default;
	~result_base_void_helper() noexcept = default;

	//The two branch constructors are the only way in.
	result_base_void_helper(result_value<Void>&& value) noexcept:
		base_type(std::move(value))
	{}

	result_base_void_helper(result_error<E>&& error) noexcept:
		base_type(std::move(error))
	{}

	//The assignment operator is a template, so it is not a special member and
	//nothing inherits it: each layer has to name it.
	using base_type::operator=;

	using base_type::is_ok;
	using base_type::is_error;
	using base_type::is_exceptional;
	
	using base_type::unwrap_error;
	using base_type::get_exception;

	template<typename F>
	CEPO_NODISCARD
	auto ok(F&& callback) const
		noexcept(is_nothrow_callable<F>::value)
		-> typename std::enable_if<
				is_callable<F>::value and
				std::is_void<
					typename ::cepo::call_result<F>::type>::value,
				result_when_error<E>
			>::type
	{
		if (is_ok())
			call(std::forward<F>(callback));

		return result_when_error<E>{
			is_error() ?
			&this->get_error_unchecked() :
			nullptr,
			is_exceptional() ?
			&this->get_exceptional_unchecked() :
			nullptr
		};
	}

	CEPO_NODISCARD
	result_when_error<E> ignore_ok() const noexcept
	{
		return result_when_error<E>{
			is_error() ?
			&this->get_error_unchecked() :
			nullptr,
			is_exceptional() ?
			&this->get_exceptional_unchecked() :
			nullptr
		};
	}
};

CEPO_IMPL_NAMESPACE_END;

#endif //CEPO_RESULT_BASE_VOID_HELPER_HPP
