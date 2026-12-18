<h1 align="center">cepo::utility</h1>

<p align="center">
Small C++11 building blocks used across CEPO<br>
CEPO 各处使用的小型 C++11 构件
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

### Overview

`cepo/utility/` collects small header-only building blocks:

| Header | Contents |
|---|---|
| `nil_type.hpp` | `cepo::nil_type`, `cepo::nil`, an empty value-semantic state type |
| `priority_tag.hpp` | `cepo::priority_tag<N>` for overload-priority dispatch |
| `as_const.hpp` | `cepo::as_const`, a C++11 equivalent of `std::as_const` |
| `always_false.hpp` | `cepo::always_false<Ts...>`, a dependent false constant for static assertions |
| `void_t.hpp` | `cepo::void_t<Ts...>`, a SFINAE helper with proper substitution |
| `type_pack.hpp` | `cepo::type_pack<Ts...>`, a type list with `size` and SFINAE-friendly `at` |
| `index_sequence.hpp` | C++11 `integer_sequence`, `index_sequence` and their generators |

### Quick example

```cpp
#include "cepo/utility/index_sequence.hpp"
#include "cepo/utility/type_pack.hpp"
#include <type_traits>

template<std::size_t... Is>
int sum(cepo::index_sequence<Is...>)
{
	int total = 0;
	const int expand[] = {0, (total += static_cast<int>(Is), 0)...};
	(void)expand;
	return total;
}

static_assert(cepo::type_pack<int, char>::size == 2, "two types");
static_assert(std::is_same<
	cepo::type_pack<int, char>::at<1>, char>::value,
	"second type");

int main()
{
	return sum(cepo::make_index_sequence<5>{}) == 10 ? 0 : 1;
}
```

### Details

- `nil_type` is the counterpart of `std::monostate`. All instances compare
  equal; `==`, `<=` and `>=` are always true, and `!=`, `<` and `>` are always
  false. `cepo::nil` has internal linkage, so use it as a value, not by address.
- `priority_tag<N>` derives from `priority_tag<N - 1>` down to
  `priority_tag<0>`. Overloads taking progressively lower-priority tags are
  selected by best-match conversion; CEPO uses it in callable detection.
- `as_const(lvalue)` returns `const T&` for an lvalue and is deleted for an
  rvalue, so constness cannot be added to a temporary.
- `always_false<Ts...>::value` is always `false` but depends on its template
  arguments, making it safe in a `static_assert` inside a template.
- `void_t<Ts...>` uses the `void_t_struct` indirection so substitution of the
  arguments is guaranteed; a missing member type becomes SFINAE rather than a
  hard error.
- `type_pack<Ts...>::size` counts the types. `at<I>` is an alias to the `I`-th
  type; an out-of-range `I` has no `type`, so it can be used in detection.
- `integer_sequence<T, Values...>` has `value_type` and a constexpr `size()`.
  `index_sequence<Is...>` is the `std::size_t` specialization.
  `make_index_sequence<N>` generates `index_sequence<0, 1, ..., N - 1>`,
  `make_integer_sequence<T, N>` casts those values to `T`, and
  `index_sequence_for<Ts...>` uses `sizeof...(Ts)` as the count. `T` must be
  integral.

These are implementation building blocks first and public utilities second.
Prefer the component-level headers (`cepo/optional.hpp`, `cepo/callable/...`,
and so on) when a higher-level interface exists.

### Limitations

- The index-sequence generator uses linear template recursion; extremely large
  counts can hit compiler template-depth limits.
- `make_integer_sequence<T, Count>` casts indices to `T`; the caller is
  responsible for choosing a count representable by `T`.

---

<a id="简体中文"></a>

## 简体中文

### 概览

`cepo/utility/` 收集了一组小型的纯头文件构件：

| 头文件 | 内容 |
|---|---|
| `nil_type.hpp` | `cepo::nil_type`、`cepo::nil`，具有值语义的空状态类型 |
| `priority_tag.hpp` | `cepo::priority_tag<N>`，用于重载优先级分派 |
| `as_const.hpp` | `cepo::as_const`，C++11 版的 `std::as_const` |
| `always_false.hpp` | `cepo::always_false<Ts...>`，用于静态断言的依赖假常量 |
| `void_t.hpp` | `cepo::void_t<Ts...>`，保证实参替换的 SFINAE 辅助 |
| `type_pack.hpp` | `cepo::type_pack<Ts...>`，带 `size` 与支持 SFINAE 的 `at` 的类型列表 |
| `index_sequence.hpp` | C++11 的 `integer_sequence`、`index_sequence` 及其生成器 |

### 快速示例

```cpp
#include "cepo/utility/index_sequence.hpp"
#include "cepo/utility/type_pack.hpp"
#include <type_traits>

template<std::size_t... Is>
int sum(cepo::index_sequence<Is...>)
{
	int total = 0;
	const int expand[] = {0, (total += static_cast<int>(Is), 0)...};
	(void)expand;
	return total;
}

static_assert(cepo::type_pack<int, char>::size == 2, "两个类型");
static_assert(std::is_same<
	cepo::type_pack<int, char>::at<1>, char>::value,
	"第二个类型");

int main()
{
	return sum(cepo::make_index_sequence<5>{}) == 10 ? 0 : 1;
}
```

### 细节

- `nil_type` 对应 `std::monostate`。所有实例相等；`==`、`<=`、`>=` 恒为 true，
  `!=`、`<`、`>` 恒为 false。`cepo::nil` 具有内部链接，应按值使用而不是取地址。
- `priority_tag<N>` 一直继承到 `priority_tag<0>`。接受更低优先级标签的重载通过
  最佳匹配转换被选中；CEPO 在可调用对象探测中使用它。
- `as_const(lvalue)` 对左值返回 `const T&`，对右值的重载被删除，因此不能给临时
  对象添加 const。
- `always_false<Ts...>::value` 恒为 `false`，但依赖于模板实参，适合在模板内的
  `static_assert` 中使用。
- `void_t<Ts...>` 通过 `void_t_struct` 间接层保证实参被替换；缺失的成员类型会成为
  SFINAE，而不是硬错误。
- `type_pack<Ts...>::size` 给出类型个数。`at<I>` 是第 `I` 个类型的别名；越界的
  `I` 没有 `type`，因此可用于探测。
- `integer_sequence<T, Values...>` 提供 `value_type` 与 constexpr `size()`。
  `index_sequence<Is...>` 是 `std::size_t` 特化。
  `make_index_sequence<N>` 生成 `index_sequence<0, 1, ..., N - 1>`，
  `make_integer_sequence<T, N>` 把这些值转换为 `T`，
  `index_sequence_for<Ts...>` 使用 `sizeof...(Ts)` 作为个数。`T` 必须是整型。

这些构件首先是实现基础，其次才是公开工具。若存在更高层接口，应优先包含组件级
头文件（`cepo/optional.hpp`、`cepo/callable/...` 等）。

### 限制

- 索引序列生成器使用线性模板递归；极大的个数可能触及编译器的模板深度限制。
- `make_integer_sequence<T, Count>` 会把下标转换为 `T`；调用方需保证 `Count`
  能被 `T` 表示。
