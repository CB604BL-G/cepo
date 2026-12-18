<h1 align="center">cepo::callable</h1>

<p align="center">
Callable introspection and invocation for C++11<br>
C++11 的可调用对象自省与调用
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

### Overview

The `cepo/callable/` headers provide two groups of tools:

- **Introspection**: `callable_traits`, `callable_traits_of`, `arg_list`,
  `arg_type_at`, `call_result`, `is_callable` and `is_nothrow_callable`.
  `callable_traits` stores its fixed parameter pack as `cepo::type_pack` from
  `cepo/utility/type_pack.hpp`.
- **Invocation**: `cepo::call`, which dispatches through three call categories.

The headers are used throughout CEPO: `variant::visit` invokes visitors with
`cepo::call`, `result` callbacks are constrained with `is_callable` and
`call_result`, and comparators use `is_callable`/`is_nothrow_callable` to decide
whether a comparison operator exists.

`cepo::call` is intentionally not `std::invoke`. It covers one call operation
for function objects, function pointers and pointer-to-member functions; it does
not implement the full INVOKE rules (for example `reference_wrapper`
unwrapping or data-member access).

`call_category_macros.hpp`, `t_tags.hpp`, `has_unique_call_operator.hpp` and
`has_unoverloaded_operator.hpp` are implementation headers. Include the public
headers above instead. `cepo/utility/void_t.hpp` and
`cepo/utility/type_pack.hpp` are the corresponding public utility headers.

### Quick example

```cpp
#include "cepo/callable/call.hpp"
#include "cepo/callable/call_result.hpp"
#include "cepo/callable/is_callable.hpp"
#include "cepo/callable/traits.hpp"
#include <type_traits>

struct handler
{
	int operator()(int value) const { return value * 2; }
};

static_assert(cepo::is_callable<handler, int>::value, "handler is callable");
static_assert(std::is_same<
	cepo::call_result<handler, int>::type, int>::value,
	"handler returns int");
static_assert(cepo::callable_traits_of<const handler&>::fixed_arg_count == 1,
	"one fixed argument");

int main()
{
	handler h;
	if (cepo::call(h, 3) != 6)
		return 1;

	auto add = [](int a, int b) { return a + b; };
	return cepo::call(add, 2, 3) == 5 ? 0 : 2;
}
```

### Call categories and `call`

`cepo::call(f, args...)` selects one of three categories by overload resolution
with `cepo::priority_tag`:

| Category | Expression | Example |
|---|---|---|
| basic | `f(args...)` | functor, lambda, function pointer |
| pointer-to-member by object | `(obj.*f)(args...)` | `cepo::call(&C::method, obj, 1)` |
| pointer-to-member by pointer | `(ptr->*f)(args...)` | `cepo::call(&C::method, &obj, 1)` |

Separate overloads handle `void` and non-`void` results, so `void` calls work
without inventing a dummy return value. Arguments are forwarded with
`std::forward`; a consumer taking `T&&` receives an rvalue when the caller
passes an rvalue. `call` is `noexcept` exactly when `is_nothrow_callable` for
the same argument types is `true`.

A call with no matching category is removed by SFINAE; there is no deleted
fallback. Data-member pointers and `std::reference_wrapper` unwrapping are not
supported.

### `callable_traits`

`callable_traits<F>` matches a callable **type** exactly. It supports:

- plain function types, including C-style variadics (`R(Args..., ...)`);
- abominable function types with `const`, `volatile`, `&` and `&&`
  qualifiers;
- function pointers;
- member-function pointers with any cv/ref qualification;
- classes with a single, non-overloaded `operator()` (functors and lambdas).

Its members are:

| Member | Meaning |
|---|---|
| `is_c_style_variadic_function` | the type ends in `...` |
| `is_pointer_to_function` | `R(*)(Args...)` |
| `is_pointer_to_member_function` | `R(C::*)(Args...)` with qualifiers |
| `is_const_qualified`, `is_volatile_qualified` | cv qualifiers of the function type |
| `is_ref_qualified`, `is_lvalue_ref_qualified`, `is_rvalue_ref_qualified` | ref qualifiers of the function type |
| `fixed_arg_types` | `cepo::type_pack<Args...>` of the fixed parameters |
| `fixed_arg_count` | number of fixed parameters |
| `arg_type_at<I>` | the `I`-th fixed parameter type |
| `return_type` | the return type |
| `class_type` | the class of a member pointer or a unique-`operator()` class; absent for plain function types |

The traits are SFINAE-friendly: a type that matches no specialization has no
members at all, so detection through `void_t`-style probes reports false
instead of causing a hard error. In particular `class_type` is absent rather
than set to a sentinel, and absence does not by itself mean the type is not
callable - use `cepo::is_callable` for that.

`callable_traits_of<F>` is a convenience alias that strips top-level cv and
reference qualifiers before selecting the specialization. Qualifiers that are
part of a function type, such as `int(int) const &`, are preserved. A class with
an overloaded or template `operator()` cannot be reduced to a single signature,
so its `callable_traits` has no members; `cepo::call` and `is_callable` still
work with such objects.

`noexcept` is not part of a function type in C++11, so the traits do not
consider it.

### `arg_list`

`arg_list<Args...>` stores a type list.

- `size` is the number of types.
- `at<I>::type` is the `I`-th type. An out-of-range `I` is a hard compile-time
  error.
- `try_at<I>` is SFINAE-friendly: its `value` is `false` for an out-of-range
  index and it has no member `type` in that case. Valid indices expose both
  `value == true` and `type`.

`arg_type_at<F, I>` is shorthand for
`callable_traits<F>::arg_type_at<I>`.

### `call_result`

`call_result<F, Args...>::type` is the result type of the selected call.
`call_result<F, Args...>::value` reports whether the expression is callable.

For a non-callable expression, `value` is `false` and `type` is `void` as a
sentinel. Use `value` (or `cepo::is_callable`) to distinguish that case from a
genuine `void`-returning call.

### `is_callable` and `is_nothrow_callable`

- `is_callable<F, Args...>::value` is `true` when any of the three call
  categories can be formed, including member calls through an object or a
  pointer.
- `is_nothrow_callable<F, Args...>::value` is `true` when that call is
  `noexcept`. A `false` result does not distinguish "not callable" from
  "callable but throwing".

In C++11 and C++14, `noexcept` is not part of a function type, so the noexcept
specification of function references, function pointers and member-function
pointers cannot be observed through the type system. Reliable results are
limited to functors and lambdas. The member-pointer overloads are compiled only
when `__cpp_noexcept_function_type` is defined.

### Limitations

- `callable_traits` requires a unique `operator()`; overloaded and generic
  callables cannot be introspected this way.
- `cepo::call` is a narrow single-call operation, not a full `std::invoke`.
- `is_nothrow_callable` cannot observe noexcept on function/member pointers
  before C++17.
- No support for data-member pointers or `reference_wrapper` unwrapping.

---

<a id="简体中文"></a>

## 简体中文

### 概览

`cepo/callable/` 下的头文件提供两类工具：

- **类型自省**：`callable_traits`、`callable_traits_of`、`arg_list`、
  `arg_type_at`、`call_result`、`is_callable` 与 `is_nothrow_callable`。
  `callable_traits` 将固定形参包保存为 `cepo/utility/type_pack.hpp` 中的
  `cepo::type_pack`。
- **调用**：`cepo::call`，通过三种调用类别分派。

这些头文件在 CEPO 内部被广泛使用：`variant::visit` 通过 `cepo::call` 调用访问者，
`result` 的回调由 `is_callable` 与 `call_result` 约束，比较器则用
`is_callable`/`is_nothrow_callable` 判断比较运算符是否存在。

`cepo::call` 有意不等同于 `std::invoke`。它只覆盖函数对象、函数指针与成员函数
指针的一次调用，不实现完整的 INVOKE 规则（例如 `reference_wrapper` 解包或数据
成员访问）。

`call_category_macros.hpp`、`t_tags.hpp`、`has_unique_call_operator.hpp` 与
`has_unoverloaded_operator.hpp` 是实现头文件，请包含上述公开头文件而不是它们。
`cepo/utility/void_t.hpp` 与 `cepo/utility/type_pack.hpp` 是对应的公开工具头文件。

### 快速示例

```cpp
#include "cepo/callable/call.hpp"
#include "cepo/callable/call_result.hpp"
#include "cepo/callable/is_callable.hpp"
#include "cepo/callable/traits.hpp"
#include <type_traits>

struct handler
{
	int operator()(int value) const { return value * 2; }
};

static_assert(cepo::is_callable<handler, int>::value, "handler 可调用");
static_assert(std::is_same<
	cepo::call_result<handler, int>::type, int>::value,
	"handler 返回 int");
static_assert(cepo::callable_traits_of<const handler&>::fixed_arg_count == 1,
	"一个固定参数");

int main()
{
	handler h;
	if (cepo::call(h, 3) != 6)
		return 1;

	auto add = [](int a, int b) { return a + b; };
	return cepo::call(add, 2, 3) == 5 ? 0 : 2;
}
```

### 调用类别与 `call`

`cepo::call(f, args...)` 通过 `cepo::priority_tag` 的重载决议选择以下三种类别之一：

| 类别 | 表达式 | 示例 |
|---|---|---|
| 基本调用 | `f(args...)` | 函数对象、lambda、函数指针 |
| 成员函数指针经对象调用 | `(obj.*f)(args...)` | `cepo::call(&C::method, obj, 1)` |
| 成员函数指针经指针调用 | `(ptr->*f)(args...)` | `cepo::call(&C::method, &obj, 1)` |

针对 `void` 与非 `void` 返回分别提供重载，因此 `void` 调用无需构造假的返回值。
实参由 `std::forward` 转发：调用方传入右值时，接收 `T&&` 的消费者会得到右值。
当且仅当相同实参类型的 `is_nothrow_callable` 为 `true` 时，`call` 为 `noexcept`。

没有匹配类别的调用会通过 SFINAE 移除，并不存在删除的兜底重载。不支持数据成员
指针，也不会解包 `std::reference_wrapper`。

### `callable_traits`

`callable_traits<F>` 精确匹配可调用**类型**。它支持：

- 普通函数类型，包括 C 风格变参函数（`R(Args..., ...)`）；
- 带 `const`、`volatile`、`&`、`&&` 限定的非常规函数类型；
- 函数指针；
- 带任意 cv/ref 限定的成员函数指针；
- 只有一个非重载 `operator()` 的类（函数对象与 lambda）。

成员如下：

| 成员 | 含义 |
|---|---|
| `is_c_style_variadic_function` | 类型以 `...` 结尾 |
| `is_pointer_to_function` | `R(*)(Args...)` |
| `is_pointer_to_member_function` | `R(C::*)(Args...)`（可带限定） |
| `is_const_qualified`、`is_volatile_qualified` | 函数类型的 cv 限定 |
| `is_ref_qualified`、`is_lvalue_ref_qualified`、`is_rvalue_ref_qualified` | 函数类型的 ref 限定 |
| `fixed_arg_types` | 固定形参构成的 `cepo::type_pack<Args...>` |
| `fixed_arg_count` | 固定形参个数 |
| `arg_type_at<I>` | 第 `I` 个固定形参类型 |
| `return_type` | 返回类型 |
| `class_type` | 成员指针或唯一 `operator()` 类所属的类；普通函数类型没有该成员 |

这些 traits 支持 SFINAE：不匹配任何特化的类型完全没有成员，因此通过 `void_t`
风格的探测会得到 false，而不是硬性编译错误。特别是 `class_type` 在不存在时是
“没有该成员”，而不是哨兵值；成员缺失本身也不表示该类型不可调用，是否可调用
应使用 `cepo::is_callable` 判断。

`callable_traits_of<F>` 是便捷别名，在选择特化前去掉顶层 cv 与引用限定。属于
函数类型本身的限定（如 `int(int) const &`）会被保留。若类的 `operator()` 被重载
或是模板，该类型不能归约为单一签名，其 `callable_traits` 没有成员；此时
`cepo::call` 与 `is_callable` 仍然可用。

C++11 中 `noexcept` 不属于函数类型，因此这些 traits 不考虑它。

### `arg_list`

`arg_list<Args...>` 保存类型列表。

- `size` 是类型个数。
- `at<I>::type` 是第 `I` 个类型。越界的 `I` 是硬性编译错误。
- `try_at<I>` 支持 SFINAE 探测：越界时 `value` 为 `false` 且没有成员 `type`；
  有效时同时提供 `value == true` 与 `type`。

`arg_type_at<F, I>` 是 `callable_traits<F>::arg_type_at<I>` 的简写。

### `call_result`

`call_result<F, Args...>::type` 是所选调用的结果类型，
`call_result<F, Args...>::value` 表示该表达式是否可调用。

不可调用时 `value` 为 `false`，`type` 是哨兵 `void`。应使用 `value`（或
`cepo::is_callable`）区分它与真正返回 `void` 的调用。

### `is_callable` 与 `is_nothrow_callable`

- `is_callable<F, Args...>::value` 在三种调用类别中任一种成立时为 `true`，
  包括经对象或指针调用成员函数。
- `is_nothrow_callable<F, Args...>::value` 在该调用为 `noexcept` 时为 `true`。
  `false` 不区分“不可调用”与“可调用但可能抛出”。

在 C++11/14 中，`noexcept` 不属于函数类型，因此无法通过类型系统观察函数引用、
函数指针与成员函数指针的 noexcept 说明。可靠结果仅限于函数对象与 lambda。
成员函数指针的重载仅在定义 `__cpp_noexcept_function_type` 时参与编译。

### 限制

- `callable_traits` 要求唯一的 `operator()`；重载与泛型可调用对象无法用这种方式自省。
- `cepo::call` 是狭窄的一次调用操作，不是完整的 `std::invoke`。
- C++17 之前 `is_nothrow_callable` 无法观察函数/成员函数指针的 noexcept。
- 不支持数据成员指针与 `reference_wrapper` 解包。
