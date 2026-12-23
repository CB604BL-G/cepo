<h1 align="center">cepo::make_unique</h1>

<p align="center">
C++11 make_unique with a bounded-array extension<br>
带定长数组扩展的 C++11 make_unique
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

### Overview

`cepo::make_unique` is the C++11 equivalent of `std::make_unique`, with one
CEPO extension: a bounded array type such as `int[5]` can be used without
passing a size, because the bound is already part of the type.

The header is `cepo/memory/make_unique.hpp`; the result is always a
`std::unique_ptr`. No custom allocator or deleter is supported.

### Quick example

```cpp
#include "cepo/memory/make_unique.hpp"
#include <string>

struct point
{
	int x;
	int y;

	point(int a, int b) : x(a), y(b) {}
};

int main()
{
	auto p = cepo::make_unique<point>(1, 2);
	auto value = cepo::make_unique<int>(7);
	auto dynamic = cepo::make_unique<int[]>(4);
	auto fixed = cepo::make_unique<int[5]>();

	if (p->x != 1 or *value != 7 or dynamic[0] != 0 or fixed[4] != 0)
		return 1;

	return 0;
}
```

### API

| Form | Constraint | Result |
|---|---|---|
| `make_unique<T>(args...)` | `T` is not an array and is constructible from `args...` | `std::unique_ptr<T>` |
| `make_unique<T>(size)` | `T` is an unbounded array (`T[]`) and its element type is default-constructible | `std::unique_ptr<typename std::remove_extent<T>::type[]>` |
| `make_unique<T>()` | `T` is a bounded array (`T[N]`) and its element type is default-constructible | `std::unique_ptr<typename std::remove_extent<T>::type[]>` |

Arguments are perfectly forwarded to `T`'s constructor. Array forms value-
initialize every element with `new U[n]()`. The bounded form is CEPO-specific;
`std::make_unique` has no such overload.

The result of `make_unique<int[5]>()` is `std::unique_ptr<int[]>`, not
`std::unique_ptr<int[5]>`. A fixed-size `unique_ptr` type would not own the
array correctly, so the array-specialized `unique_ptr` is used instead. The
bound is checked at compile time when the overload is selected.

Multi-dimensional arrays keep their inner extents: `make_unique<int[2][3]>()`
returns `std::unique_ptr<int[][3]>`, and
`make_unique<int[][3]>(2)` returns the same type with a runtime outer bound.

Each overload is removed from overload resolution when its constraint is not
met, so code can detect unsupported uses with SFINAE. `make_unique` is not
`noexcept`: allocation may throw.

### Limitations

- No allocator or custom deleter overloads.
- The bounded-array form takes no constructor arguments; elements must be
  default-constructible.
- The unbounded-array form takes exactly one size argument; it cannot forward
  arguments to element constructors.
- `std::unique_ptr<T[N]>` is never returned; use the array-specialized
  `std::unique_ptr<T[]>` semantics.

---

<a id="简体中文"></a>

## 简体中文

### 概览

`cepo::make_unique` 是 `std::make_unique` 的 C++11 等价实现，并带有一个 CEPO
扩展：可以直接使用 `int[5]` 这样的定长数组类型而无需传大小，因为上界已经是类型
的一部分。

头文件是 `cepo/memory/make_unique.hpp`；返回值始终是 `std::unique_ptr`。不支持
自定义分配器或删除器。

### 快速示例

```cpp
#include "cepo/memory/make_unique.hpp"
#include <string>

struct point
{
	int x;
	int y;

	point(int a, int b) : x(a), y(b) {}
};

int main()
{
	auto p = cepo::make_unique<point>(1, 2);
	auto value = cepo::make_unique<int>(7);
	auto dynamic = cepo::make_unique<int[]>(4);
	auto fixed = cepo::make_unique<int[5]>();

	if (p->x != 1 or *value != 7 or dynamic[0] != 0 or fixed[4] != 0)
		return 1;

	return 0;
}
```

### 接口

| 形式 | 约束 | 结果 |
|---|---|---|
| `make_unique<T>(args...)` | `T` 不是数组，且可由 `args...` 构造 | `std::unique_ptr<T>` |
| `make_unique<T>(size)` | `T` 是无界数组（`T[]`），元素类型可默认构造 | `std::unique_ptr<typename std::remove_extent<T>::type[]>` |
| `make_unique<T>()` | `T` 是定长数组（`T[N]`），元素类型可默认构造 | `std::unique_ptr<typename std::remove_extent<T>::type[]>` |

实参被完美转发给 `T` 的构造函数。数组形式用 `new U[n]()` 对每个元素进行值初始化。
定长数组形式是 CEPO 特有的；`std::make_unique` 没有该重载。

`make_unique<int[5]>()` 的结果是 `std::unique_ptr<int[]>`，而不是
`std::unique_ptr<int[5]>`。固定大小的 `unique_ptr` 类型无法正确拥有数组，因此使用
数组特化的 `unique_ptr`。上界在重载选择时已完成编译期检查。

多维数组会保留内层维度：`make_unique<int[2][3]>()` 返回
`std::unique_ptr<int[][3]>`，`make_unique<int[][3]>(2)` 返回相同类型，只是外层
边界在运行时给出。

当约束不满足时，对应重载会从重载集中移除，因此可用 SFINAE 检测不支持的用法。
`make_unique` 不声明 `noexcept`，因为分配可能抛出异常。

### 限制

- 没有分配器或自定义删除器重载。
- 定长数组形式不接受构造函数实参；元素必须可默认构造。
- 无界数组形式只接受一个大小参数，不能把实参转发给元素构造函数。
- 永远不会返回 `std::unique_ptr<T[N]>`；请使用数组特化的
  `std::unique_ptr<T[]>` 语义。
