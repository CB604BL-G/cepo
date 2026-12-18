<h1 align="center">cepo::variant</h1>

<p align="center">
A C++11 tagged union with a constrained interface<br>
受限接口的 C++11 标签联合体
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

### Overview

`cepo::variant<Ts...>` stores one alternative at a time in an aligned union.
It does not allocate, and `index()` reports which alternative is alive;
`variant_npos` (a `static_cast<std::size_t>(-1)`) means no alternative is
alive.

The public interface covers construction and assignment, `emplace`, `swap`,
checked payload access (`get`, `get_if`, `holds_alternative`), the type queries
`variant_size` and `variant_alternative`, and single-variant `visit`. Wrong
access and visiting a valueless variant throw `cepo::bad_variant_access`.

This is not a drop-in replacement for `std::variant`. This version has no
comparison operators and no multi-variant `visit` overloads; the remaining
differences are listed under [Limitations](#limitations).

### Quick example

```cpp
#include "cepo/variant.hpp"
#include <string>

struct size_visitor
{
	int operator()(int) const { return 0; }
	int operator()(const std::string& s) const
	{
		return static_cast<int>(s.size());
	}
};

int main()
{
	cepo::variant<int, std::string> value(7);
	if (not cepo::holds_alternative<int>(value))
		return 1;
	if (cepo::get<int>(value) != 7)
		return 2;

	cepo::get<int>(value) = 9;
	if (*cepo::get_if<int>(&value) != 9)
		return 3;

	std::string& text = value.emplace<std::string>("cepo");
	if (text != "cepo" or value.index() != 1)
		return 4;
	if (cepo::visit(size_visitor(), value) != 4)
		return 5;

	cepo::variant<int, std::string> other(1);
	value.swap(other);
	if (value.index() != 0 or cepo::get<int>(value) != 1 or
		other.index() != 1 or cepo::get<std::string>(other) != "cepo")
		return 6;

	return 0;
}
```

### Constraints

| Constraint | Detail |
|---|---|
| At least one alternative | `sizeof...(Ts) > 0` |
| Object type | arrays, references, `void` and function types are rejected |
| Non-array | an array passes `std::is_object` and can be destructible, but the resulting variant cannot be copied; arrays are rejected explicitly |
| Destructible | every alternative must be destructible |
| Unique | no two alternatives may be the same type; `int` and `const int` are different types and may coexist |
| Default construction | only when the first alternative, with top-level cv removed, is default-constructible |
| Value construction/assignment | the selected alternative must be constructible/assignable from the value, and the conversion must not be narrowing |

Duplicate alternatives used to compile until an assignment tried to choose
between them; they are now rejected when the variant type is formed. Array
alternatives are rejected for the same reason: they produce a half-usable type
that can be default-constructed but not copied.

### Construction and assignment

- The default constructor value-initializes the first alternative and sets
  `index()` to 0. Its `noexcept` specification follows that alternative.
- The converting constructor selects the best non-narrowing, unambiguous
  alternative. If no alternative matches, or several match ambiguously, the
  constructor is removed from the overload set.
- Assigning a value either assigns in place when the target alternative is
  already alive, or destroys the current alternative and constructs the new one
  in its storage. If the construction throws, the exception propagates and the
  variant becomes valueless (`index() == variant_npos`).
- Copy and move assignment from another variant follow the special-member rules
  below.

### Special members

Availability and triviality are computed from the alternatives:

| Operation | Available when |
|---|---|
| copy constructor | every alternative is copy-constructible |
| move constructor | every alternative is move-constructible |
| copy assignment | every alternative is copy-constructible and copy-assignable |
| move assignment | every alternative is move-constructible and move-assignable |
| destructor | every alternative is destructible |

An operation is trivial when the corresponding operations on all alternatives
are trivial. For the assignment operators this also requires the alternatives
to be trivially destructible; the copy and move constructors only require the
corresponding constructor to be trivial. If any alternative lacks an operation,
the variant's corresponding special member is deleted rather than failing later
inside its body.

### Copy-assignment deviation

CEPO deviates from `[variant.assign]` in one branch. When
`index() != rhs.index()`, the alternative held by `rhs` may throw when
copy-constructed, and
that alternative is nothrow move-constructible, the standard falls back to
`this->operator=(variant(rhs))`: a temporary is copy-constructed first, so a
throwing copy leaves `*this` untouched. CEPO does not take that fallback; it
destroys the current alternative and copies the source alternative in place. If
that copy construction throws, the destination is left valueless
(`is_valueless_by_exception()` is true, `index() == variant_npos`).

The full rationale and the standard wording it is based on are in the comment
at the top of `include/cepo/variant.hpp`.

### Payload access

- `cepo::bad_variant_access` derives from `std::exception` and is thrown by
  `get` and `visit` when the requested alternative is not alive, including when
  the variant is valueless. Its `what()` returns a fixed descriptive message.
- `get<I>(v)` and `get<T>(v)` have overloads for `variant&`, `const variant&`,
  `variant&&` and `const variant&&`; the return type is a reference to the
  stored alternative with the value category and cv-qualification implied by
  the variant argument. `get<T>` selects an alternative by exact type
  (`std::is_same`), so `int` and `const int` remain distinct alternatives. An
  out-of-range `I` or a `T` that is not an alternative is rejected at compile
  time. If the variant holds a different alternative or is valueless, `get`
  throws `bad_variant_access`; `get` is not `noexcept`.
- `get_if<I>(v)` and `get_if<T>(v)` accept `variant*` or `const variant*`,
  return the corresponding pointer type (`alternative*` or
  `const alternative*`), and are `noexcept`. They return `nullptr` when the
  pointer is null, the index or type does not match the live alternative, or
  the variant is valueless. An out-of-range `I` or a `T` that is not an
  alternative is rejected at compile time.
- `holds_alternative<T>(v)` is `noexcept`, uses the same exact type lookup as
  `get<T>`, returns `true` exactly when `T` is the live alternative, and
  returns `false` for a valueless variant. A `T` that is not an alternative is
  rejected at compile time.
- `variant_size<V>` provides `value` equal to the number of alternatives for
  `variant<Ts...>` and its `const`, `volatile` and `const volatile` forms.
- `variant_alternative<I, V>::type` names the `I`-th alternative, with the
  top-level cv-qualification of `V` propagated onto it (for example
  `const T`). An out-of-range `I` is rejected at compile time.
- `variant_npos` is `static_cast<std::size_t>(-1)`; `index()` returns it only
  when the variant is valueless.

### Visitation

`visit(visitor, v)` is provided for `variant&`, `const variant&`, `variant&&`
and `const variant&&`. Only the single-variant overloads exist in this version.

- The visitor must be callable for every alternative with the value category
  implied by the variant argument: `T&`, `const T&`, `T&&` or `const T&&`
  respectively (with any cv-qualification already on `T`). A visitor that only
  handles lvalue references therefore cannot be used on an rvalue variant.
- If every call returns the same type `R`, `visit` returns `R`; if every call
  returns `void`, `visit` returns `void`. Reference return types such as `int&`
  are preserved, so a non-const lvalue visit can yield an assignable
  expression. If any alternative is not callable with the matching value
  category or the return types are not all identical, the call is ill-formed
  (a static assertion reports the violated requirement).
- The visitor is forwarded rather than copied: lvalue visitors are invoked as
  lvalues, and rvalue-only visitors can be passed as temporaries. Invocation
  goes through `cepo::call`.
- If the variant is valueless, `visit` throws `bad_variant_access`. Because of
  that runtime throw, `visit` is not declared `noexcept`, even when every
  visitor overload is `noexcept`.

### emplace

- `v.emplace<T>(args...)` constructs the alternative whose type is exactly `T`
  in place and returns a reference to it (`T&`). It is rejected at compile time
  when `T` is not an alternative of the variant.
- `v.emplace<I>(args...)` constructs the `I`-th alternative and returns a
  reference to it with type `variant_alternative<I, variant<Ts...>>::type&`.
  An out-of-range `I` and arguments that cannot construct the selected
  alternative are rejected at compile time.
- Both forms destroy the currently held alternative first, if any. If the new
  alternative's constructor throws, the exception propagates and the variant
  is left valueless (`index() == variant_npos`). Calling `emplace` on a
  valueless variant skips the destruction and can restore a live alternative.
- Construction strips top-level cv-qualification from the alternative type, as
  the constructors do; the returned reference still has the alternative's
  declared type.

### swap

- `v.swap(other)` and the free `swap(lhs, rhs)` in namespace `cepo` exchange the
  contents of two variants. Both require every alternative to be
  move-constructible and swappable. The free overload is removed from overload
  resolution when the requirement is not met; calling the member `swap` then
  fails a static assertion.
- Both overloads are `noexcept` exactly when every alternative is nothrow
  move-constructible, nothrow swappable and nothrow destructible.
- When both variants hold the same alternative index, the stored values are
  exchanged with `using std::swap; swap(a, b)`, so an ADL-found swap
  customization is used.
- When the indices differ, values are exchanged through move construction and
  temporary storage. Valueless variants are handled: swapping a valueless
  variant with a valued one moves the value across and leaves the source
  valueless; swapping two valueless variants is a no-op, as is self-swap.
- If a move construction throws during a cross-index swap, the exception
  propagates and no live object is leaked; a variant whose destination could
  not be constructed is left valueless. If the first move into the temporary
  throws, both variants keep their current alternatives.

### Validity rules

- `index()` returns the zero-based alternative index, or `variant_npos` when
  the variant is valueless.
- `is_valueless_by_exception()` is equivalent to `index() == variant_npos`.
- Destroying a variant destroys the live alternative; a valueless variant
  destroys nothing.
- Moving from a variant leaves the source's index unchanged. The moved-from
  payload is valid but unspecified.
- On a valueless variant, `get` and `visit` throw `bad_variant_access`,
  `get_if` returns `nullptr` and `holds_alternative` returns `false`. `emplace`
  can recover from the valueless state.

<a id="limitations"></a>

### Limitations

This version of `cepo::variant` intentionally keeps a smaller surface than
`std::variant`:

- No comparison operators (`==`, `!=`, `<`, `<=`, `>`, `>=`).
- Only single-variant `visit`; there are no multi-variant overloads.
- No `in_place_index` or `in_place_type` constructor tags; construction is
  limited to the default and converting constructors plus `emplace`.
- The copy-assignment deviation described above.
- The valueless query is named `is_valueless_by_exception()` rather than
  `valueless_by_exception()`.
- The additional constraints listed above, including rejecting arrays and
  duplicate alternatives when the variant type is formed.

---

<a id="简体中文"></a>

## 简体中文

### 概览

`cepo::variant<Ts...>` 在对齐的 union 中一次存放一个替代类型。它不进行堆分配，
`index()` 报告当前存活的替代类型；`variant_npos`（即
`static_cast<std::size_t>(-1)`）表示没有存活的替代类型。

公开接口包括构造与赋值、`emplace`、`swap`、带检查的载荷访问（`get`、`get_if`、
`holds_alternative`）、类型查询 `variant_size` 与 `variant_alternative`，以及
单 variant 版本的 `visit`。错误访问以及访问无值 variant 会抛出
`cepo::bad_variant_access`。

它不是 `std::variant` 的完全替代品。本版本尚未提供比较运算符与多 variant 版本的
`visit` 重载；其余差异见下文[限制](#limitations-cn)。

### 快速示例

```cpp
#include "cepo/variant.hpp"
#include <string>

struct size_visitor
{
	int operator()(int) const { return 0; }
	int operator()(const std::string& s) const
	{
		return static_cast<int>(s.size());
	}
};

int main()
{
	cepo::variant<int, std::string> value(7);
	if (not cepo::holds_alternative<int>(value))
		return 1;
	if (cepo::get<int>(value) != 7)
		return 2;

	cepo::get<int>(value) = 9;
	if (*cepo::get_if<int>(&value) != 9)
		return 3;

	std::string& text = value.emplace<std::string>("cepo");
	if (text != "cepo" or value.index() != 1)
		return 4;
	if (cepo::visit(size_visitor(), value) != 4)
		return 5;

	cepo::variant<int, std::string> other(1);
	value.swap(other);
	if (value.index() != 0 or cepo::get<int>(value) != 1 or
		other.index() != 1 or cepo::get<std::string>(other) != "cepo")
		return 6;

	return 0;
}
```

### 约束

| 约束 | 说明 |
|---|---|
| 至少一个替代类型 | `sizeof...(Ts) > 0` |
| 对象类型 | 拒绝数组、引用、`void` 与函数类型 |
| 非数组 | 数组能通过 `std::is_object`，也可能可析构，但得到的 variant 无法复制；因此显式拒绝数组 |
| 可析构 | 每个替代类型都必须可析构 |
| 唯一 | 不允许两个相同的替代类型；`int` 与 `const int` 是不同类型，可以共存 |
| 默认构造 | 仅当第一个替代类型去掉顶层 cv 后可默认构造时存在 |
| 值构造/赋值 | 选中的替代类型必须可由该值构造/赋值，且转换不能是窄化转换 |

重复的替代类型过去可以通过类本身的编译，直到赋值时需要在两者之间选择才报错；
现在在形成 variant 类型时就拒绝。数组替代类型也出于同样的理由被拒绝：它会
产生一个能默认构造、却不能复制的半可用类型。

### 构造与赋值

- 默认构造函数对第一个替代类型进行值初始化，并将 `index()` 设为 0；其
  `noexcept` 规格跟随该替代类型。
- 转换构造函数选择最佳的、非窄化且无歧义的替代类型。若没有匹配项，或有多个
  歧义匹配，该构造函数会从重载集中移除。
- 对值赋值时，若目标替代类型已经存活，则原地赋值；否则销毁当前替代类型并在
  其存储中构造新类型。若构造抛出，异常向外传播，variant 变为无值状态
  （`index() == variant_npos`）。
- 从另一个 variant 复制/移动赋值时，遵循下面的特殊成员函数规则。

### 特殊成员函数

可用性与平凡性由替代类型计算：

| 操作 | 可用条件 |
|---|---|
| 复制构造 | 每个替代类型都可复制构造 |
| 移动构造 | 每个替代类型都可移动构造 |
| 复制赋值 | 每个替代类型都可复制构造且可复制赋值 |
| 移动赋值 | 每个替代类型都可移动构造且可移动赋值 |
| 析构 | 每个替代类型都可析构 |

当所有替代类型的对应操作都平凡时，该操作为平凡。对赋值运算符，还要求替代
类型可平凡析构；复制/移动构造只要求对应的构造函数平凡。若任一替代类型缺少
对应操作，variant 的相应特殊成员函数会被删除，而不是在函数体内部延迟报错。

### 复制赋值的偏离

CEPO 在 `[variant.assign]` 的一个分支上有意偏离标准。当
`index() != rhs.index()`、`rhs` 持有的替代类型复制构造可能抛出、且该替代类型移动构造
不抛出时，标准会退回到 `this->operator=(variant(rhs))`：先复制构造一个临时
对象，因此复制抛出时 `*this` 保持不变。CEPO 不采用该回退，而是销毁当前替代
类型并原地复制来源替代类型。若这次复制构造抛出，目标对象会处于无值状态
（`is_valueless_by_exception()` 为真，`index() == variant_npos`）。

完整理由及其依据的标准措辞见 `include/cepo/variant.hpp` 顶部的注释。

### 载荷访问

- `cepo::bad_variant_access` 派生自 `std::exception`，由 `get` 与 `visit` 在
  请求的替代类型并未存活时抛出，包括 variant 处于无值状态时；其 `what()`
  返回固定的说明文本。
- `get<I>(v)` 与 `get<T>(v)` 提供 `variant&`、`const variant&`、`variant&&`
  与 `const variant&&` 重载；返回类型是所存替代类型的引用，其值类别与
  cv 限定跟随 variant 实参。`get<T>` 按精确类型（`std::is_same`）选择替代
  类型，因此 `int` 与 `const int` 仍是不同的替代类型。越界的 `I` 或不属于
  替代类型的 `T` 会在编译期被拒绝。若 variant 持有其它替代类型或处于无值
  状态，`get` 抛出 `bad_variant_access`；`get` 不是 `noexcept`。
- `get_if<I>(v)` 与 `get_if<T>(v)` 接受 `variant*` 或 `const variant*`，返回
  对应的指针类型（`alternative*` 或 `const alternative*`），并且是
  `noexcept`。当指针为空、下标或类型与存活替代类型不匹配，或 variant 处于
  无值状态时返回 `nullptr`。越界的 `I` 或不属于替代类型的 `T` 会在编译期被
  拒绝。
- `holds_alternative<T>(v)` 是 `noexcept`，与 `get<T>` 使用相同的精确类型
  查找；仅当 `T` 正是当前存活的替代类型时返回 `true`，无值状态返回
  `false`。不属于替代类型的 `T` 会在编译期被拒绝。
- `variant_size<V>` 为 `variant<Ts...>` 及其 `const`、`volatile`、
  `const volatile` 形式提供表示替代类型数量的 `value`。
- `variant_alternative<I, V>::type` 表示第 `I` 个替代类型，并传播 `V` 的顶层
  cv 限定（例如得到 `const T`）。越界的 `I` 会在编译期被拒绝。
- `variant_npos` 为 `static_cast<std::size_t>(-1)`；仅当 variant 处于无值
  状态时 `index()` 才返回它。

### 访问者调用

`visit(visitor, v)` 提供 `variant&`、`const variant&`、`variant&&` 与
`const variant&&` 重载。本版本仅提供单 variant 版本的重载。

- 访问者必须能对每个替代类型以实参 variant 所要求的值类别被调用：分别是
  `T&`、`const T&`、`T&&` 或 `const T&&`（并保留 `T` 自身已有的 cv 限定）。
  因此只接受左值引用的访问者不能用于右值 variant。
- 若所有调用的返回类型都是同一个 `R`，`visit` 返回 `R`；若所有调用都返回
  `void`，`visit` 也返回 `void`。`int&` 之类的引用返回类型会被保留，因此对
  非 const 左值 variant 的访问结果可以作为可赋值表达式使用。只要有一个替代
  类型在对应值类别下不可调用，或返回类型不完全一致，该调用即为非良构（由
  静态断言报告违反的约束）。
- 访问者会被转发而不是复制：左值访问者按左值调用，只能在右值上调用的访问者
  可以作为临时对象传入。调用通过 `cepo::call` 完成。
- 若 variant 处于无值状态，`visit` 抛出 `bad_variant_access`。由于存在这一
  运行时抛出，即使所有访问者重载都是 `noexcept`，`visit` 也没有声明为
  `noexcept`。

### emplace

- `v.emplace<T>(args...)` 原地构造类型恰好为 `T` 的替代类型，并返回它的引用
  （`T&`）。若 `T` 不是 variant 的替代类型，会在编译期被拒绝。
- `v.emplace<I>(args...)` 构造第 `I` 个替代类型，并返回
  `variant_alternative<I, variant<Ts...>>::type&` 类型的引用。越界的 `I` 或
  无法构造所选替代类型的实参会在编译期被拒绝。
- 两种形式都会先销毁当前存活的替代类型（如果有）。若新替代类型的构造函数
  抛出，异常向外传播，variant 变为无值状态（`index() == variant_npos`）。对
  无值 variant 调用 `emplace` 时跳过销毁步骤，因此可以恢复出存活的替代类型。
- 与构造函数一样，构造时会去掉替代类型的顶层 cv 限定；返回的引用仍保留该
  替代类型声明的类型。

### swap

- `v.swap(other)` 与命名空间 `cepo` 中的自由函数 `swap(lhs, rhs)` 交换两个
  variant 的内容。两者都要求每个替代类型可移动构造且可交换。不满足该要求时，
  自由重载会从重载解析中移除；调用成员 `swap` 则会触发静态断言失败。
- 当且仅当每个替代类型都可 `noexcept` 移动构造、可 `noexcept` 交换且可
  `noexcept` 析构时，两个重载都是 `noexcept`。
- 当两个 variant 持有相同的替代类型下标时，通过先 `using std::swap;` 再调用
  `swap(a, b)` 来交换所存值，因此会使用 ADL 找到的 `swap` 定制。
- 当下标不同时，通过移动构造与临时存储交换值。无值状态也会被处理：无值
  variant 与有值 variant 交换时值会移动过去，来源变为无值；两个无值 variant
  交换以及自交换均为空操作。
- 若跨下标交换时某次移动构造抛出，异常向外传播且不会泄漏存活对象；目标位置
  无法完成构造的 variant 会处于无值状态。若第一次移入临时对象的构造就抛出，
  两个 variant 都保持各自当前的下标。

### 有效性规则

- `index()` 返回从 0 开始的替代类型下标；无值时返回 `variant_npos`。
- `is_valueless_by_exception()` 等价于 `index() == variant_npos`。
- 析构 variant 时会析构存活的替代类型；无值状态不析构任何对象。
- 从 variant 移动后，来源的下标保持不变；被移动的载荷处于有效但未指定的状态。
- 对无值 variant，`get` 与 `visit` 抛出 `bad_variant_access`，`get_if` 返回
  `nullptr`，`holds_alternative` 返回 `false`；`emplace` 可以从无值状态恢复。

<a id="limitations-cn"></a>

### 限制

本版本的 `cepo::variant` 有意保持比 `std::variant` 更小的接口面：

- 没有比较运算符（`==`、`!=`、`<`、`<=`、`>`、`>=`）。
- 只有单 variant 的 `visit`，没有多 variant 重载。
- 没有 `in_place_index` 或 `in_place_type` 构造标签；构造仅支持默认构造、转换
  构造以及 `emplace`。
- 上文所述的复制赋值偏离。
- 无值查询命名为 `is_valueless_by_exception()`，而非
  `valueless_by_exception()`。
- 上文列出的附加约束，包括在形成 variant 类型时拒绝数组与重复替代类型。
