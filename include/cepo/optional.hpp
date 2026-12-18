//Copyright (c) 2026 CB604BL
//CEPO - C++ Eleven Patches Open-source
#ifndef CEPO_OPTIONAL_HPP
#define CEPO_OPTIONAL_HPP

#include "cepo/callable/is_callable.hpp"
#include "cepo/callable/is_nothrow_callable.hpp"
#include "cepo/comparator/equal_to.hpp"
#include "cepo/comparator/greater.hpp"
#include "cepo/comparator/greater_equal.hpp"
#include "cepo/comparator/less.hpp"
#include "cepo/comparator/less_equal.hpp"
#include "cepo/comparator/not_equal_to.hpp"
#include "cepo/configs/namespace_macro.hpp"
#include "cepo/optional/bad_optional_access.hpp"
#include "cepo/variant.hpp"
#include <initializer_list>
#include <type_traits>
#include <utility>

CEPO_NAMESPACE_START;

template<typename T>
class optional;

struct nullopt_t
{
	struct init {};

	explicit constexpr nullopt_t(init) noexcept {}
};

constexpr nullopt_t nullopt{nullopt_t::init{}};

struct in_place_t
{
	explicit constexpr in_place_t() noexcept {}
};

constexpr in_place_t in_place{};

CEPO_NAMESPACE_END;

CEPO_IMPL_NAMESPACE_START;

template<typename T>
struct optional_empty
{};

template<typename T>
struct optional_is_optional
	: std::false_type
{};

template<typename T>
struct optional_is_optional<optional<T>>
	: std::true_type
{};

template<typename T>
struct optional_swap_traits
	: variant_swap_traits<optional_empty<T>, T>
{};

template<typename U>
struct optional_is_comparable_value
	: std::integral_constant<
		bool,
		not optional_is_optional<typename std::decay<U>::type>::value and
		not std::is_same<typename std::decay<U>::type, nullopt_t>::value
	>
{};

//True when T can be direct- or copy-initialized from an lvalue or rvalue W
//with or without const. Converting optional<U> constructors and assignments
//step aside when T could consume the whole optional<U> instead of its
//contained value.
template<typename T, typename W>
struct optional_converts_from_any_cvref
	: std::integral_constant<
		bool,
		std::is_constructible<T, W&>::value or
		std::is_convertible<W&, T>::value or
		std::is_constructible<T, W>::value or
		std::is_convertible<W, T>::value or
		std::is_constructible<T, const W&>::value or
		std::is_convertible<const W&, T>::value or
		std::is_constructible<T, const W>::value or
		std::is_convertible<const W, T>::value
	>
{};

template<
	typename T,
	typename U,
	typename = typename std::remove_cv<T>::type
>
struct optional_construct_from_contained_value
	: std::integral_constant<
		bool,
		not optional_converts_from_any_cvref<T, optional<U>>::value
	>
{};

//When T is (possibly cv-qualified) bool the converting constructor from
//optional<U> stays available: optional<U>'s explicit operator bool() would
//otherwise let the value constructor consume the whole optional.
template<typename T, typename U>
struct optional_construct_from_contained_value<T, U, bool>
	: std::true_type
{};

template<typename T, typename W>
struct optional_assigns_from_any_cvref
	: std::integral_constant<
		bool,
		std::is_assignable<T&, W&>::value or
		std::is_assignable<T&, const W&>::value or
		std::is_assignable<T&, W&&>::value or
		std::is_assignable<T&, const W&&>::value
	>
{};

CEPO_IMPL_NAMESPACE_END;

CEPO_NAMESPACE_START;

//optional<T> stores at most one T. It is implemented over
//cepo::variant<impl::optional_empty<T>, T>, using the variant's checked access
//to reach the contained value; the stored variant index 0 is disengaged and
//index 1 is engaged. A variant left valueless by an exception also reads as
//disengaged, and reset, emplace and assignment recover from it.

//The class has the copy, move and destruction constraints of T: those special
//members are available and trivial exactly when the corresponding operations
//on T are. Copy and move operations follow T for noexcept; default
//construction and destruction are unconditionally noexcept, and a throwing T
//destructor terminates if it escapes an engaged optional's destructor.
template<typename T>
class optional
{
	static_assert(
		std::is_object<T>::value,
		"cepo::optional: T must be an object type (no references, void or functions).");
	static_assert(
		not std::is_array<T>::value,
		"cepo::optional: T cannot be an array type.");
	static_assert(
		std::is_destructible<T>::value,
		"cepo::optional: T must be destructible.");
	static_assert(
		not std::is_same<typename std::remove_cv<T>::type, nullopt_t>::value and
		not std::is_same<typename std::remove_cv<T>::type, in_place_t>::value,
		"cepo::optional: T cannot be nullopt_t or in_place_t.");

private:
	using storage_type = ::cepo::variant<impl::optional_empty<T>, T>;

	storage_type storage_;

	T& get_unchecked() noexcept
	{
		return *::cepo::get_if<1>(&storage_);
	}

	const T& get_unchecked() const noexcept
	{
		return *::cepo::get_if<1>(&storage_);
	}

public:
	using value_type = T;

	optional() noexcept = default;

	optional(nullopt_t) noexcept
		: storage_()
	{
	}

	optional(const optional&) = default;
	optional(optional&&) = default;

	template<
		typename... Args,
		typename std::enable_if<
			std::is_constructible<T, Args&&...>::value,
			bool
		>::type = true
	>
	explicit optional(in_place_t, Args&&... args)
		noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
		: storage_()
	{
		storage_.template emplace<1>(std::forward<Args>(args)...);
	}

	template<
		typename U,
		typename... Args,
		typename std::enable_if<
			std::is_constructible<T, std::initializer_list<U>&, Args&&...>::value,
			bool
		>::type = true
	>
	explicit optional(in_place_t, std::initializer_list<U> il, Args&&... args)
		noexcept(std::is_nothrow_constructible<
			T,
			std::initializer_list<U>&,
			Args&&...
		>::value)
		: storage_()
	{
		storage_.template emplace<1>(il, std::forward<Args>(args)...);
	}

	template<
		typename U = typename std::remove_cv<T>::type,
		typename DecayedU = typename std::decay<U>::type,
		typename std::enable_if<
			not std::is_same<
				optional<T>,
				typename std::remove_cv<
					typename std::remove_reference<U>::type
				>::type
			>::value and
			not std::is_same<DecayedU, in_place_t>::value and
			not (
				std::is_same<typename std::remove_cv<T>::type, bool>::value and
				impl::optional_is_optional<DecayedU>::value
			) and
			std::is_constructible<T, U&&>::value and
			std::is_convertible<U&&, T>::value,
			bool
		>::type = true
	>
	optional(U&& value)
		noexcept(std::is_nothrow_constructible<T, U&&>::value)
		: storage_()
	{
		storage_.template emplace<1>(std::forward<U>(value));
	}

	template<
		typename U = typename std::remove_cv<T>::type,
		typename DecayedU = typename std::decay<U>::type,
		typename std::enable_if<
			not std::is_same<
				optional<T>,
				typename std::remove_cv<
					typename std::remove_reference<U>::type
				>::type
			>::value and
			not std::is_same<DecayedU, in_place_t>::value and
			not (
				std::is_same<typename std::remove_cv<T>::type, bool>::value and
				impl::optional_is_optional<DecayedU>::value
			) and
			std::is_constructible<T, U&&>::value and
			not std::is_convertible<U&&, T>::value,
			bool
		>::type = true
	>
	explicit optional(U&& value)
		noexcept(std::is_nothrow_constructible<T, U&&>::value)
		: storage_()
	{
		storage_.template emplace<1>(std::forward<U>(value));
	}

	template<
		typename U,
		typename std::enable_if<
			not std::is_same<T, U>::value and
			std::is_constructible<T, const U&>::value and
			impl::optional_construct_from_contained_value<T, U>::value and
			std::is_convertible<const U&, T>::value,
			bool
		>::type = true
	>
	optional(const optional<U>& other)
		noexcept(std::is_nothrow_constructible<T, const U&>::value)
		: storage_()
	{
		if (other.has_value())
			storage_.template emplace<1>(*other);
	}

	template<
		typename U,
		typename std::enable_if<
			not std::is_same<T, U>::value and
			std::is_constructible<T, const U&>::value and
			impl::optional_construct_from_contained_value<T, U>::value and
			not std::is_convertible<const U&, T>::value,
			bool
		>::type = true
	>
	explicit optional(const optional<U>& other)
		noexcept(std::is_nothrow_constructible<T, const U&>::value)
		: storage_()
	{
		if (other.has_value())
			storage_.template emplace<1>(*other);
	}

	template<
		typename U,
		typename std::enable_if<
			not std::is_same<T, U>::value and
			std::is_constructible<T, U&&>::value and
			impl::optional_construct_from_contained_value<T, U>::value and
			std::is_convertible<U&&, T>::value,
			bool
		>::type = true
	>
	optional(optional<U>&& other)
		noexcept(std::is_nothrow_constructible<T, U&&>::value)
		: storage_()
	{
		if (other.has_value())
			storage_.template emplace<1>(std::move(*other));
	}

	template<
		typename U,
		typename std::enable_if<
			not std::is_same<T, U>::value and
			std::is_constructible<T, U&&>::value and
			impl::optional_construct_from_contained_value<T, U>::value and
			not std::is_convertible<U&&, T>::value,
			bool
		>::type = true
	>
	explicit optional(optional<U>&& other)
		noexcept(std::is_nothrow_constructible<T, U&&>::value)
		: storage_()
	{
		if (other.has_value())
			storage_.template emplace<1>(std::move(*other));
	}

	~optional() noexcept = default;

	optional& operator=(const optional&) = default;
	optional& operator=(optional&&) = default;

	optional& operator=(nullopt_t) noexcept
	{
		reset();
		return *this;
	}

	template<
		typename U = typename std::remove_cv<T>::type,
		typename DecayedU = typename std::decay<U>::type,
		typename std::enable_if<
			not std::is_same<
				optional<T>,
				typename std::remove_cv<
					typename std::remove_reference<U>::type
				>::type
			>::value and
			not (std::is_scalar<T>::value and std::is_same<T, DecayedU>::value) and
			std::is_constructible<T, U&&>::value and
			std::is_assignable<T&, U&&>::value,
			bool
		>::type = true
	>
	optional& operator=(U&& value)
		noexcept(
			std::is_nothrow_constructible<T, U&&>::value and
			std::is_nothrow_assignable<T&, U&&>::value)
	{
		if (has_value())
			get_unchecked() = std::forward<U>(value);
		else
			storage_.template emplace<1>(std::forward<U>(value));
		return *this;
	}

	template<
		typename U,
		typename std::enable_if<
			not std::is_same<T, U>::value and
			std::is_constructible<T, const U&>::value and
			std::is_assignable<T&, const U&>::value and
			not impl::optional_converts_from_any_cvref<T, optional<U>>::value and
			not impl::optional_assigns_from_any_cvref<T, optional<U>>::value,
			bool
		>::type = true
	>
	optional& operator=(const optional<U>& other)
		noexcept(
			std::is_nothrow_constructible<T, const U&>::value and
			std::is_nothrow_assignable<T&, const U&>::value)
	{
		if (other.has_value())
		{
			if (has_value())
				get_unchecked() = *other;
			else
				storage_.template emplace<1>(*other);
		}
		else
			reset();
		return *this;
	}

	template<
		typename U,
		typename std::enable_if<
			not std::is_same<T, U>::value and
			std::is_constructible<T, U&&>::value and
			std::is_assignable<T&, U&&>::value and
			not impl::optional_converts_from_any_cvref<T, optional<U>>::value and
			not impl::optional_assigns_from_any_cvref<T, optional<U>>::value,
			bool
		>::type = true
	>
	optional& operator=(optional<U>&& other)
		noexcept(
			std::is_nothrow_constructible<T, U&&>::value and
			std::is_nothrow_assignable<T&, U&&>::value)
	{
		if (other.has_value())
		{
			if (has_value())
				get_unchecked() = std::move(*other);
			else
				storage_.template emplace<1>(std::move(*other));
		}
		else
			reset();
		return *this;
	}

	T* operator->() noexcept
	{
		return ::cepo::get_if<1>(&storage_);
	}

	const T* operator->() const noexcept
	{
		return ::cepo::get_if<1>(&storage_);
	}

	T& operator*() & noexcept
	{
		return *::cepo::get_if<1>(&storage_);
	}

	const T& operator*() const & noexcept
	{
		return *::cepo::get_if<1>(&storage_);
	}

	T&& operator*() && noexcept
	{
		return std::move(*::cepo::get_if<1>(&storage_));
	}

	const T&& operator*() const && noexcept
	{
		return std::move(*::cepo::get_if<1>(&storage_));
	}

	explicit operator bool() const noexcept
	{
		return has_value();
	}

	bool has_value() const noexcept
	{
		return storage_.index() == 1;
	}

	T& value() &
	{
		if (not has_value())
			throw bad_optional_access();
		return get_unchecked();
	}

	const T& value() const &
	{
		if (not has_value())
			throw bad_optional_access();
		return get_unchecked();
	}

	T&& value() &&
	{
		if (not has_value())
			throw bad_optional_access();
		return std::move(get_unchecked());
	}

	const T&& value() const &&
	{
		if (not has_value())
			throw bad_optional_access();
		return std::move(get_unchecked());
	}

	template<typename U = typename std::remove_cv<T>::type>
	typename std::enable_if<
		std::is_copy_constructible<T>::value and
		std::is_convertible<U&&, T>::value,
		T
	>::type value_or(U&& default_value) const &
	{
		if (has_value())
			return T(get_unchecked());
		return static_cast<T>(std::forward<U>(default_value));
	}

	template<typename U = typename std::remove_cv<T>::type>
	typename std::enable_if<
		std::is_move_constructible<T>::value and
		std::is_convertible<U&&, T>::value,
		T
	>::type value_or(U&& default_value) &&
	{
		if (has_value())
			return T(std::move(get_unchecked()));
		return static_cast<T>(std::forward<U>(default_value));
	}

	template<typename... Args>
	typename std::enable_if<
		std::is_constructible<T, Args&&...>::value,
		T&
	>::type emplace(Args&&... args)
		noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
	{
		storage_.template emplace<1>(std::forward<Args>(args)...);
		return get_unchecked();
	}

	template<typename U, typename... Args>
	typename std::enable_if<
		std::is_constructible<T, std::initializer_list<U>&, Args&&...>::value,
		T&
	>::type emplace(std::initializer_list<U> il, Args&&... args)
		noexcept(std::is_nothrow_constructible<
			T,
			std::initializer_list<U>&,
			Args&&...
		>::value)
	{
		storage_.template emplace<1>(il, std::forward<Args>(args)...);
		return get_unchecked();
	}

	void reset() noexcept
	{
		storage_.template emplace<0>();
	}

	//The engaged side is only destroyed after its value has been moved into the
	//other side, so a throwing move construction leaves both has_value() results
	//unchanged. Each stored variant is updated through its own emplace, which
	//also recovers from a previous dominating valueless state.
	void swap(optional& other)
		noexcept(impl::optional_swap_traits<T>::nothrow)
	{
		static_assert(
			impl::optional_swap_traits<T>::swappable,
			"cepo::optional::swap: T must be move-constructible and swappable.");
		if (this == &other)
			return;

		if (has_value())
		{
			if (other.has_value())
			{
				using std::swap;
				swap(get_unchecked(), other.get_unchecked());
			}
			else
			{
				other.storage_.template emplace<1>(std::move(get_unchecked()));
				reset();
			}
		}
		else if (other.has_value())
		{
			storage_.template emplace<1>(std::move(other.get_unchecked()));
			other.reset();
		}
	}
};

template<typename T>
typename std::enable_if<
	impl::optional_swap_traits<T>::swappable,
	void
>::type swap(optional<T>& lhs, optional<T>& rhs)
	noexcept(impl::optional_swap_traits<T>::nothrow)
{
	lhs.swap(rhs);
}

//LWG 2766: block std::swap from falling back to moving whole optionals when
//T is not swappable or not move-constructible, so swapping is unavailable
//exactly when T cannot be swapped.
template<typename T>
typename std::enable_if<
	not impl::optional_swap_traits<T>::swappable,
	void
>::type swap(optional<T>&, optional<T>&) = delete;

template<typename T, typename U>
typename std::enable_if<
	is_callable<comparator::equal_to, const T&, const U&>::value,
	bool
>::type operator==(const optional<T>& lhs, const optional<U>& rhs)
	noexcept(is_nothrow_callable<comparator::equal_to, const T&, const U&>::value)
{
	if (lhs.has_value() != rhs.has_value())
		return false;
	if (not lhs.has_value())
		return true;
	return comparator::equal_to{}(*lhs, *rhs);
}

template<typename T, typename U>
typename std::enable_if<
	is_callable<comparator::not_equal_to, const T&, const U&>::value,
	bool
>::type operator!=(const optional<T>& lhs, const optional<U>& rhs)
	noexcept(is_nothrow_callable<comparator::not_equal_to, const T&, const U&>::value)
{
	if (lhs.has_value() != rhs.has_value())
		return true;
	if (not lhs.has_value())
		return false;
	return comparator::not_equal_to{}(*lhs, *rhs);
}

template<typename T, typename U>
typename std::enable_if<
	is_callable<comparator::less, const T&, const U&>::value,
	bool
>::type operator<(const optional<T>& lhs, const optional<U>& rhs)
	noexcept(is_nothrow_callable<comparator::less, const T&, const U&>::value)
{
	if (lhs.has_value() and rhs.has_value())
		return comparator::less{}(*lhs, *rhs);
	return not lhs.has_value() and rhs.has_value();
}

template<typename T, typename U>
typename std::enable_if<
	is_callable<comparator::less_equal, const T&, const U&>::value,
	bool
>::type operator<=(const optional<T>& lhs, const optional<U>& rhs)
	noexcept(is_nothrow_callable<comparator::less_equal, const T&, const U&>::value)
{
	if (lhs.has_value() and rhs.has_value())
		return comparator::less_equal{}(*lhs, *rhs);
	return not lhs.has_value();
}

template<typename T, typename U>
typename std::enable_if<
	is_callable<comparator::greater, const T&, const U&>::value,
	bool
>::type operator>(const optional<T>& lhs, const optional<U>& rhs)
	noexcept(is_nothrow_callable<comparator::greater, const T&, const U&>::value)
{
	if (lhs.has_value() and rhs.has_value())
		return comparator::greater{}(*lhs, *rhs);
	return lhs.has_value() and not rhs.has_value();
}

template<typename T, typename U>
typename std::enable_if<
	is_callable<comparator::greater_equal, const T&, const U&>::value,
	bool
>::type operator>=(const optional<T>& lhs, const optional<U>& rhs)
	noexcept(is_nothrow_callable<comparator::greater_equal, const T&, const U&>::value)
{
	if (lhs.has_value() and rhs.has_value())
		return comparator::greater_equal{}(*lhs, *rhs);
	return lhs.has_value() or not rhs.has_value();
}

template<typename T>
bool operator==(const optional<T>& opt, nullopt_t) noexcept
{
	return not opt.has_value();
}

template<typename T>
bool operator==(nullopt_t, const optional<T>& opt) noexcept
{
	return not opt.has_value();
}

template<typename T>
bool operator!=(const optional<T>& opt, nullopt_t) noexcept
{
	return opt.has_value();
}

template<typename T>
bool operator!=(nullopt_t, const optional<T>& opt) noexcept
{
	return opt.has_value();
}

template<typename T>
bool operator<(const optional<T>&, nullopt_t) noexcept
{
	return false;
}

template<typename T>
bool operator<(nullopt_t, const optional<T>& opt) noexcept
{
	return opt.has_value();
}

template<typename T>
bool operator<=(const optional<T>& opt, nullopt_t) noexcept
{
	return not opt.has_value();
}

template<typename T>
bool operator<=(nullopt_t, const optional<T>&) noexcept
{
	return true;
}

template<typename T>
bool operator>(const optional<T>& opt, nullopt_t) noexcept
{
	return opt.has_value();
}

template<typename T>
bool operator>(nullopt_t, const optional<T>&) noexcept
{
	return false;
}

template<typename T>
bool operator>=(const optional<T>&, nullopt_t) noexcept
{
	return true;
}

template<typename T>
bool operator>=(nullopt_t, const optional<T>& opt) noexcept
{
	return not opt.has_value();
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::equal_to, const T&, const U&>::value,
	bool
>::type operator==(const optional<T>& lhs, const U& rhs)
	noexcept(is_nothrow_callable<comparator::equal_to, const T&, const U&>::value)
{
	return lhs.has_value() and comparator::equal_to{}(*lhs, rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::not_equal_to, const T&, const U&>::value,
	bool
>::type operator!=(const optional<T>& lhs, const U& rhs)
	noexcept(is_nothrow_callable<comparator::not_equal_to, const T&, const U&>::value)
{
	return not lhs.has_value() or comparator::not_equal_to{}(*lhs, rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::less, const T&, const U&>::value,
	bool
>::type operator<(const optional<T>& lhs, const U& rhs)
	noexcept(is_nothrow_callable<comparator::less, const T&, const U&>::value)
{
	return not lhs.has_value() or comparator::less{}(*lhs, rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::less_equal, const T&, const U&>::value,
	bool
>::type operator<=(const optional<T>& lhs, const U& rhs)
	noexcept(is_nothrow_callable<comparator::less_equal, const T&, const U&>::value)
{
	return not lhs.has_value() or comparator::less_equal{}(*lhs, rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::greater, const T&, const U&>::value,
	bool
>::type operator>(const optional<T>& lhs, const U& rhs)
	noexcept(is_nothrow_callable<comparator::greater, const T&, const U&>::value)
{
	return lhs.has_value() and comparator::greater{}(*lhs, rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::greater_equal, const T&, const U&>::value,
	bool
>::type operator>=(const optional<T>& lhs, const U& rhs)
	noexcept(is_nothrow_callable<comparator::greater_equal, const T&, const U&>::value)
{
	return lhs.has_value() and comparator::greater_equal{}(*lhs, rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::equal_to, const U&, const T&>::value,
	bool
>::type operator==(const U& lhs, const optional<T>& rhs)
	noexcept(is_nothrow_callable<comparator::equal_to, const U&, const T&>::value)
{
	return rhs.has_value() and comparator::equal_to{}(lhs, *rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::not_equal_to, const U&, const T&>::value,
	bool
>::type operator!=(const U& lhs, const optional<T>& rhs)
	noexcept(is_nothrow_callable<comparator::not_equal_to, const U&, const T&>::value)
{
	return not rhs.has_value() or comparator::not_equal_to{}(lhs, *rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::less, const U&, const T&>::value,
	bool
>::type operator<(const U& lhs, const optional<T>& rhs)
	noexcept(is_nothrow_callable<comparator::less, const U&, const T&>::value)
{
	return rhs.has_value() and comparator::less{}(lhs, *rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::less_equal, const U&, const T&>::value,
	bool
>::type operator<=(const U& lhs, const optional<T>& rhs)
	noexcept(is_nothrow_callable<comparator::less_equal, const U&, const T&>::value)
{
	return rhs.has_value() and comparator::less_equal{}(lhs, *rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::greater, const U&, const T&>::value,
	bool
>::type operator>(const U& lhs, const optional<T>& rhs)
	noexcept(is_nothrow_callable<comparator::greater, const U&, const T&>::value)
{
	return not rhs.has_value() or comparator::greater{}(lhs, *rhs);
}

template<typename T, typename U>
typename std::enable_if<
	impl::optional_is_comparable_value<U>::value and
	is_callable<comparator::greater_equal, const U&, const T&>::value,
	bool
>::type operator>=(const U& lhs, const optional<T>& rhs)
	noexcept(is_nothrow_callable<comparator::greater_equal, const U&, const T&>::value)
{
	return not rhs.has_value() or comparator::greater_equal{}(lhs, *rhs);
}

template<typename T, typename... Args>
typename std::enable_if<
	std::is_constructible<T, Args&&...>::value,
	optional<T>
>::type make_optional(Args&&... args)
	noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
{
	return optional<T>(in_place, std::forward<Args>(args)...);
}

template<typename T>
typename std::enable_if<
	std::is_constructible<typename std::decay<T>::type, T>::value,
	optional<typename std::decay<T>::type>
>::type make_optional(T&& value)
	noexcept(std::is_nothrow_constructible<
		optional<typename std::decay<T>::type>,
		T
	>::value)
{
	using decayed_type = typename std::decay<T>::type;
	return optional<decayed_type>(std::forward<T>(value));
}

template<typename T, typename U, typename... Args>
typename std::enable_if<
	std::is_constructible<T, std::initializer_list<U>&, Args&&...>::value,
	optional<T>
>::type make_optional(std::initializer_list<U> il, Args&&... args)
	noexcept(std::is_nothrow_constructible<
		T,
		std::initializer_list<U>&,
		Args&&...
	>::value)
{
	return optional<T>(in_place, il, std::forward<Args>(args)...);
}

CEPO_NAMESPACE_END;

#endif //CEPO_OPTIONAL_HPP
