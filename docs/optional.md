<h1 align="center">cepo::optional</h1>

<p align="center">
A C++11 optional value with a constrained interface<br>
受限接口的 C++11 可选值
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

### Overview

`cepo::optional<T>` stores either a value of `T` or no value. It is
implemented over `cepo::variant<impl::optional_empty<T>, T>`: the disengaged
state is variant index 0, and the engaged state is index 1. A variant made
valueless by a throwing operation also reads as disengaged, and `emplace`,
`reset` and assignment can recover from it.

The public interface covers construction and assignment, `has_value`, the
explicit `operator bool`, `value`, `value_or`, `operator*` and `operator->`,
`emplace`, `reset`, `swap`, the six comparison operators, and `make_optional`.
Checked access throws `cepo::bad_optional_access`.

This is not a drop-in replacement for `std::optional`. The differences and
intentional enhancements are listed under [Limitations](#limitations).

### Quick example

```cpp
#include "cepo/optional.hpp"
#include <string>

cepo::optional<std::string> find_name(int id)
{
	if (id == 1)
		return cepo::optional<std::string>(cepo::in_place, "Ada");
	return cepo::nullopt;
}

int main()
{
	auto name = find_name(1);
	if (not name)
		return 1;
	if (*name != "Ada" or name->size() != 3)
		return 2;

	name.emplace("Grace");
	if (name.value() != "Grace")
		return 3;

	name.reset();
	if (name.has_value() or name.value_or("default") != "default")
		return 4;

	auto other = cepo::make_optional<int>(7);
	if (other == cepo::nullopt or *other != 7)
		return 5;

	return 0;
}
```

### Constraints

| Constraint | Detail |
|---|---|
| Object type | `T` must be an object type; references, `void` and functions are rejected |
| Non-array | array types are rejected explicitly |
| Destructible | `T` must be destructible |
| Not a tag | `nullopt_t` and `in_place_t` (with cv removed) cannot be `T` |
| Value construction/assignment | `T` must be constructible/assignable from the argument; the new value is either assigned in place or constructed after destroying the old one |
| Converting construction/assignment | the source must be another `optional<U>` with `U != T`; `T` must be constructible/assignable from the contained `U` |
| Whole-optional guard | converting constructors and assignments step aside when `T` can consume the whole `optional<U>`; for cv-qualified `bool` the contained value is preferred |
| Comparison | the operands must be comparable by CEPO's comparators, whose results must be bool-testable |

A `T` that violates a class-level constraint is rejected when `optional<T>`
is formed. Function-template constraints are expressed with `enable_if`, so an
unusable constructor, assignment, `emplace`, `value_or`, `make_optional`,
comparison or `swap` simply drops out of overload resolution.

### Construction and assignment

- The default constructor and `optional(nullopt)` create a disengaged
  optional; both are `noexcept`.
- Value construction uses `U = remove_cv_t<T>` by default. It is implicit when
  `U&&` converts to `T`, and explicit otherwise. It does not compete with the
  copy/move constructors for `optional<T>` itself, and `in_place_t` is always
  reserved for the in-place constructors.
- `optional(in_place, args...)` and `optional(in_place, initializer_list<U>,
  args...)` construct `T` in place. They are explicit and are available only
  when `T` is constructible from the given arguments.
- Converting constructors from `const optional<U>&` and `optional<U>&&` read
  the contained value when the source is engaged; a disengaged source produces
  a disengaged destination. Explicitness follows the conversion from `U` to
  `T`. When `T` is cv-qualified `bool`, the converting form from
  `optional<U>` stays available even though `optional<U>` has an explicit
  `operator bool`.
- Assignment from `nullopt` calls `reset()` and is `noexcept`. Value assignment
  assigns in place when engaged and otherwise constructs the value. Converting
  assignment from `optional<U>` assigns or resets according to the source.
  All assignment operators return `*this`.
- Assigning to an engaged optional from a value whose construction throws
  leaves it disengaged. If only `T`'s assignment throws, the optional stays
  engaged and the already-assigned value is valid but unspecified.

### Special members

Copy and move constructors and assignments are defaulted, so their availability
and triviality follow `T`. A `T` that cannot be copied makes copy operations
unavailable; `const T` can be copied but not assigned. Default construction is
always available and `noexcept` because it creates no `T`. Destruction is
unconditionally `noexcept`; a throwing `T` destructor that actually escapes
terminates.

Copy and move operations carry `T`'s `noexcept` condition. In particular,
copy assignment is conditionally `noexcept` here, which is stronger than the
unconditional potentially-throwing copy assignment of libstdc++'s
`std::optional`; this is an intentional enhancement, not a violation of the
C++11 rules CEPO targets.

### Observers

- `has_value()` and the explicit `operator bool()` report engagement; both are
  `noexcept`. `operator bool` is explicit, so `if (opt)` works but implicit
  conversion to `bool` does not.
- `value()` has `&`, `const &`, `&&` and `const &&` overloads returning `T&`,
  `const T&`, `T&&` and `const T&&`. On a disengaged optional it throws
  `cepo::bad_optional_access`; it is not `noexcept`.
- `operator*` has the same four value-category overloads and returns a
  reference of the corresponding type. `operator->` returns `T*` or `const T*`.
  Calling either on a disengaged optional violates its precondition; use
  `has_value()` or `value()` when engagement is not certain.
- `value_or(fallback)` returns the contained value when engaged, otherwise
  `static_cast<T>(std::forward<U>(fallback))`. The `const &` overload requires
  copy construction and a convertible fallback; the `&&` overload requires only
  move construction. `U` defaults to `remove_cv_t<T>`, so `.value_or({})`
  works for scalar and value-initializable types. `value_or` is not declared
  `noexcept`.

`cepo::bad_optional_access` derives from `std::exception`; its `what()`
returns
`"cepo::bad_optional_access: optional does not contain a value"`.

### emplace and reset

- `emplace(args...)` destroys the current value, if any, constructs `T` from
  the forwarded arguments, and returns `T&`. An overload taking
  `std::initializer_list<U>` supports braced argument lists. Both are
  constrained by `is_constructible` and conditionally `noexcept`.
- If construction throws, no value is left alive and `has_value()` is false;
  a later `emplace` or assignment restores the value.
- `reset()` destroys the value, if any, and is `noexcept` and idempotent.

### swap

`opt.swap(other)` and the free `cepo::swap(lhs, rhs)` exchange the contents.
Both require `T` to be move-constructible and swappable; the free overload is
removed from overload resolution otherwise, and a deleted overload keeps
`std::swap` from silently moving whole optionals (LWG 2766).

- When both optionals are engaged, the contained values are exchanged with
  `using std::swap; swap(a, b)`, so an ADL-found customization is used.
- When only one side is engaged, its value is move-constructed into the other
  side and the source is reset. A throwing move propagates and leaves the
  source engaged, the destination disengaged, and no object leaked.
- Both disengaged and self-swap are no-ops.
- Both overloads are `noexcept` exactly when `T` is nothrow
  move-constructible, nothrow swappable and nothrow destructible.

### Comparison

All six operators are provided for:

- two optionals (`optional<T>` vs `optional<U>`), where a disengaged optional
  compares less than an engaged one and two disengaged optionals are equal;
- an optional and `nullopt`, in both orders;
- an optional and a value that is not itself an `optional` or `nullopt_t`, in
  both orders. A disengaged optional compares equal to no value and is less
  than any value.

Comparisons are enabled only when the corresponding `cepo::comparator` is
callable for the operand types, and are conditionally `noexcept`. Unlike C++17
`std::optional`, whose comparison operators are not `noexcept`, CEPO propagates
the comparator's `noexcept` condition.

### make_optional

`make_optional(value)` returns `optional<decay_t<T>>` containing a decayed
copy. `make_optional<T>(args...)` constructs an `optional<T>` from the given
arguments, and `make_optional<T>(initializer_list<U>, args...)` adds the
initializer-list form. Each overload is constrained by `is_constructible` and
conditionally `noexcept`.

<a id="limitations"></a>

### Limitations

- No monadic operations (`and_then`, `transform`, `or_else`).
- No `in_place_index` or `in_place_type` tags; in-place construction uses the
  single `in_place` tag.
- No `valueless_by_exception()` query. A valueless underlying variant is
  observable only as a disengaged optional; `has_value()` is false and the
  object can be recovered with `emplace`, `reset` or assignment.
- `sizeof(optional<T>)` is larger than `sizeof(std::optional<T>)` because the
  implementation reuses `cepo::variant`'s indexed storage. This is an
  implementation detail and is not part of the interface contract.
- Comparison results must be bool-testable in CEPO's sense: the result must
  convert to `bool` and support `!`. A type whose `operator bool` is available
  but whose `operator!` is deleted therefore has no comparison operators here,
  even though some standard-library implementations accept it.
- `value_or` follows the C++17 SFINAE signature (with `U` defaulted for
  braced fallbacks). The GCC 16 libstdc++ implementation applies a later
  Library DR that removes those `enable_if` constraints and returns
  `remove_cv_t<T>`; code relying on that DR is not supported.
- Copy assignment and comparisons may be `noexcept` where `std::optional`
  under C++17 is not. This is an intentional strengthening.

---

<a id="简体中文"></a>

## 简体中文

### 概览

`cepo::optional<T>` 保存一个 `T` 值，或者不保存值。它基于
`cepo::variant<impl::optional_empty<T>, T>` 实现：未参与状态对应 variant 下标
0，已参与状态对应下标 1。因构造抛出异常而变成无值的底层 variant 同样表现为
未参与，并可通过 `emplace`、`reset` 或赋值恢复。

公开接口包括构造与赋值、`has_value`、显式 `operator bool`、`value`、
`value_or`、`operator*` 与 `operator->`、`emplace`、`reset`、`swap`、六个比较
运算符以及 `make_optional`。带检查访问失败时抛出 `cepo::bad_optional_access`。

它不是 `std::optional` 的完全替代品；差异与有意的增强见下文[限制](#limitations-cn)。

### 快速示例

```cpp
#include "cepo/optional.hpp"
#include <string>

cepo::optional<std::string> find_name(int id)
{
	if (id == 1)
		return cepo::optional<std::string>(cepo::in_place, "Ada");
	return cepo::nullopt;
}

int main()
{
	auto name = find_name(1);
	if (not name)
		return 1;
	if (*name != "Ada" or name->size() != 3)
		return 2;

	name.emplace("Grace");
	if (name.value() != "Grace")
		return 3;

	name.reset();
	if (name.has_value() or name.value_or("default") != "default")
		return 4;

	auto other = cepo::make_optional<int>(7);
	if (other == cepo::nullopt or *other != 7)
		return 5;

	return 0;
}
```

### 约束

| 约束 | 说明 |
|---|---|
| 对象类型 | `T` 必须是对象类型；引用、`void` 与函数类型被拒绝 |
| 非数组 | 显式拒绝数组类型 |
| 可析构 | `T` 必须可析构 |
| 非标签类型 | 去掉 cv 后不能是 `nullopt_t` 或 `in_place_t` |
| 值构造/赋值 | `T` 必须可由实参构造/赋值；新值要么就地赋值，要么销毁旧值后构造 |
| 转换构造/赋值 | 源必须是另一个 `U != T` 的 `optional<U>`；`T` 必须可由所含的 `U` 构造/赋值 |
| 整体 optional 保护 | 当 `T` 能消费整个 `optional<U>` 时，转换构造与赋值让位；`T` 为带 cv 的 `bool` 时优先使用所含值 |
| 比较 | 操作数必须能被 CEPO 比较器比较，且结果必须可进行布尔测试 |

违反类级别约束的 `T` 在形成 `optional<T>` 时即被拒绝。函数模板的约束通过
`enable_if` 表达，因此不适用的构造函数、赋值、`emplace`、`value_or`、
`make_optional`、比较或 `swap` 只是从重载集中移除。

### 构造与赋值

- 默认构造与 `optional(nullopt)` 创建未参与的 optional，二者均为 `noexcept`。
- 值构造默认使用 `U = remove_cv_t<T>`。当 `U&&` 可转换为 `T` 时为隐式构造，
  否则为显式构造。它不与 `optional<T>` 自身的复制/移动构造竞争，并且
  `in_place_t` 始终保留给就地构造函数。
- `optional(in_place, args...)` 与 `optional(in_place,
  initializer_list<U>, args...)` 就地构造 `T`。它们是显式构造函数，仅当
  `T` 可由给定实参构造时可用。
- 从 `const optional<U>&` 与 `optional<U>&&` 的转换构造在源已参与时读取其所含
  值；未参与的源产生未参与的目标。显式性由 `U` 到 `T` 的转换决定。当 `T` 是
  带 cv 的 `bool` 时，即使 `optional<U>` 有显式 `operator bool`，转换形式仍然
  可用。
- 从 `nullopt` 赋值调用 `reset()` 且为 `noexcept`。值赋值在已参与时就地赋值，
  否则构造新值。从 `optional<U>` 的转换赋值根据源状态赋值或重置。所有赋值
  运算符都返回 `*this`。
- 对已参与的 optional 赋值时，若新值构造抛出异常，optional 变为未参与；
  若只有 `T` 的赋值抛出异常，optional 保持参与，已赋的值有效但未指定。

### 特殊成员函数

复制/移动构造与赋值均为默认实现，因此可用性与平凡性由 `T` 决定。不可复制的
`T` 使复制操作不可用；`const T` 可以复制但不能赋值。默认构造始终可用且为
`noexcept`，因为它不构造 `T`。析构无条件为 `noexcept`；若 `T` 的析构确实
抛出异常并逃逸，则终止程序。

复制与移动操作传播 `T` 的 `noexcept` 条件。特别是这里的复制赋值是条件
`noexcept` 的，比 libstdc++ 中 `std::optional` 复制赋值无条件可能抛出的行为
更强；这是有意增强，并不违反 CEPO 面向的 C++11 规则。

### 观察器

- `has_value()` 与显式 `operator bool()` 报告是否参与，均为 `noexcept`。
  `operator bool` 是显式的，因此 `if (opt)` 可用，但不会隐式转换为 `bool`。
- `value()` 有 `&`、`const &`、`&&`、`const &&` 四个重载，分别返回 `T&`、
  `const T&`、`T&&`、`const T&&`。未参与时抛出 `cepo::bad_optional_access`，
  它不是 `noexcept`。
- `operator*` 同样有四个值类别重载，返回相应类型的引用。`operator->` 返回
  `T*` 或 `const T*`。对未参与的 optional 调用二者违反前置条件；状态不确定时
  应使用 `has_value()` 或 `value()`。
- `value_or(fallback)` 在已参与时返回所含值，否则返回
  `static_cast<T>(std::forward<U>(fallback))`。`const &` 重载要求可复制构造且
  fallback 可转换；`&&` 重载只要求可移动构造。`U` 默认为 `remove_cv_t<T>`，
  因此标量与可值初始化类型可以使用 `.value_or({})`。`value_or` 未声明
  `noexcept`。

`cepo::bad_optional_access` 派生自 `std::exception`；其 `what()` 返回
`"cepo::bad_optional_access: optional does not contain a value"`。

### emplace 与 reset

- `emplace(args...)` 先销毁当前值（若有），再用转发的实参构造 `T`，返回 `T&`。
  接受 `std::initializer_list<U>` 的重载支持花括号实参列表。两者均受
  `is_constructible` 约束，并按条件声明 `noexcept`。
- 若构造抛出异常，则不会留下存活的值，`has_value()` 为 false；之后的
  `emplace` 或赋值可以恢复。
- `reset()` 销毁当前值（若有），为 `noexcept` 且可重复调用。

### swap

`opt.swap(other)` 与自由函数 `cepo::swap(lhs, rhs)` 交换内容。二者都要求 `T`
可移动构造且可交换；不满足时自由重载从重载集中移除，并保留一个删除的重载，
防止 `std::swap` 悄悄移动整个 optional（LWG 2766）。

- 双方均已参与时，通过 `using std::swap; swap(a, b)` 交换所含值，因此会使用
  ADL 找到的定制。
- 只有一方参与时，把该值移动构造到另一方，然后重置源。移动构造抛出异常时
  异常传播，源保持参与、目标未参与，且不泄漏对象。
- 双方均未参与以及自交换都是空操作。
- 当且仅当 `T` 可无异常移动构造、可无异常交换且可无异常析构时，两个重载为
  `noexcept`。

### 比较

以下组合均提供六个运算符：

- 两个 optional（`optional<T>` 与 `optional<U>`），未参与小于已参与，两个
  未参与相等；
- optional 与 `nullopt`，两个方向均可；
- optional 与既非 `optional` 也非 `nullopt_t` 的值，两个方向均可。未参与的
  optional 不等于任何值，且小于任何值。

只有当对应的 `cepo::comparator` 可用于操作数类型时才启用比较，并按条件声明
`noexcept`。与 C++17 中 `std::optional` 的比较运算符不同，CEPO 会传播比较器
的 `noexcept` 条件。

### make_optional

`make_optional(value)` 返回包含衰减后副本的 `optional<decay_t<T>>`。
`make_optional<T>(args...)` 用给定实参构造 `optional<T>`，
`make_optional<T>(initializer_list<U>, args...)` 提供初始化列表形式。每个重载
都受 `is_constructible` 约束，并按条件声明 `noexcept`。

<a id="limitations-cn"></a>

### 限制

- 没有单子操作（`and_then`、`transform`、`or_else`）。
- 没有 `in_place_index` 或 `in_place_type` 标签；就地构造只使用单个
  `in_place` 标签。
- 没有 `valueless_by_exception()` 查询。底层 variant 无值只能通过“未参与”
  观察：`has_value()` 为 false，并可用 `emplace`、`reset` 或赋值恢复。
- 由于复用 `cepo::variant` 的带下标存储，`sizeof(optional<T>)` 大于
  `sizeof(std::optional<T>)`。这是实现细节，不属于接口契约。
- 比较结果必须在 CEPO 的意义上可进行布尔测试：结果要能转换为 `bool` 且支持
  `!`。因此若某类型的 `operator bool` 可用但 `operator!` 被删除，在 CEPO 中它
  没有比较运算符，即使某些标准库实现接受该类型。
- `value_or` 遵循 C++17 的 SFINAE 签名（仅给 `U` 增加默认值以支持花括号
  fallback）。GCC 16 的 libstdc++ 应用了较新的 Library DR，移除了这些
  `enable_if` 约束并返回 `remove_cv_t<T>`；依赖该 DR 的代码不受支持。
- 复制赋值与比较在 `std::optional`（C++17）可能抛出的场合可以是 `noexcept`。
  这是有意的强化。
