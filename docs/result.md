<h1 align="center">cepo::result</h1>

<p align="center">
A move-only ok / error / exceptional result type<br>
只移动的 ok / error / exceptional 结果类型
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

### Overview

`cepo::result<T, E>` holds exactly one of three states at every moment:

- **ok** - a `T` is alive;
- **error** - an `E` is alive;
- **exceptional** - a `std::exception_ptr` is alive; neither a value nor an
  error exists.

The three payloads share a union, so a result does not allocate. Results are
move-only: copy construction and copy assignment are deleted.

A result is never built from a `T` or an `E` directly. It is built from a
pending branch:

- `cepo::result_value<T>(args...)` for the ok state;
- `cepo::result_error<E>(args...)` for the error state.

A branch holds either its payload or the exception that stopped the payload
from being constructed. Moving the branch into a result is the last step; if
that move throws, the result records the exception and becomes exceptional.

### Quick example

```cpp
#include "cepo/result.hpp"
#include <cstdio>
#include <string>

cepo::result<int, std::string> parse(bool good)
{
	if (good)
		return cepo::result_value<int>(42);
	return cepo::result_error<std::string>("bad input");
}

int main()
{
	auto good = parse(true);
	if (good.is_ok())
		std::printf("value: %d\n", good.unwrap_value());

	auto bad = parse(false);
	if (bad.is_error())
		std::printf("error: %s\n", bad.unwrap_error().c_str());
}
```

### Constraints

| Entity | Requirements |
|---|---|
| `result<T, E>` | `T` and `E` are object types (no references, `void` or functions), move-constructible, and nothrow-destructible |
| `result<void, E>` | `E` satisfies the same requirements; `const void`, `volatile void` and `const volatile void` are accepted as the value parameter |
| `result_value<T>` | `T` is an object type, move-constructible and nothrow-destructible; `result_value<void>` and the cv-`void` specializations exist |
| `result_error<E>` | `E` is an object type, move-constructible and nothrow-destructible; `result_error<void>` is ill-formed |

A `T` or `E` whose move constructor may throw can fail to produce an ok or
error result: the branch-to-result transfer may throw, and the result is then
exceptional. Only types that do not throw on move can guarantee a value state.

### API

| Member | Returns | Notes |
|---|---|---|
| `is_ok()` | `bool` | `noexcept` |
| `is_error()` | `bool` | `noexcept` |
| `is_exceptional()` | `bool` | `noexcept` |
| `unwrap_value()` | `T&` or `const T&` | non-void results only; throws `bad_result_unwrap` unless the state is ok |
| `unwrap_error()` | `const E&` | throws `bad_result_unwrap` unless the state is error |
| `get_exception()` | `std::exception_ptr` | returns a null pointer when the state is not exceptional |
| `ok(callback)` | `result_when_error<E>` | runs the callback only in the ok state |
| `ignore_ok()` | `result_when_error<E>` | skips the ok state and continues the chain |
| `error(callback)` | `result_when_exceptional` | runs the callback only in the error state |
| `ignore_error()` | `result_when_exceptional` | skips the error state and continues the chain |
| `exceptional(callback)` | `void` | runs the callback only in the exceptional state |
| `ignore_exceptional()` | `void` | ends the chain without running anything |

`ok` and `ignore_ok` are members of `result`. The other four are members of the
proxy returned by the previous stage. For a `result<void, E>` the ok callback
takes no arguments.

### The exceptional state

The exceptional state means that the last construction or assignment threw.
It is not a transient state: it persists until the object is assigned or
destroyed. `get_exception()` returns the recorded `std::exception_ptr`; rethrow
it with `std::rethrow_exception` when you need the original exception object.

Only `unwrap_value()` and `unwrap_error()` throw from the class itself. They
throw `cepo::bad_result_unwrap`, which carries a `cepo::bad_result_unwrap_reason`:

| Reason | Thrown by |
|---|---|
| `unwrap_in_exceptional_state` | either unwrap, when the state is exceptional |
| `unwrap_value_in_error_state` | `unwrap_value()`, when the state is error |
| `unwrap_error_in_ok_state` | `unwrap_error()`, when the state is ok |

`bad_result_unwrap` derives from `std::exception`, so `what()` is available in
addition to `reason()`.

### Propagation chain

The chain reads `ok -> error -> exceptional`. Each stage forwards the states
it does not handle unchanged, so a result can be handled at any point:

```cpp
r.ok([](int& value) { /* use value */ })
 .error([](const std::string& error) { /* log error */ })
 .exceptional([](const std::exception_ptr& exception) {
     /* inspect or rethrow exception */
 });
```

`ignore_ok()` and `ignore_error()` skip their callback and forward the
remaining states; `ignore_exceptional()` ends the chain. All stages but the
last are `CEPO_NODISCARD`, so dropping an unfinished chain produces a warning
where the macro is effective.

Both proxies are views. They hold pointers into the result they came from,
cannot be copied, and their members are rvalue-qualified: consume them in the
expression that produced them. A stored proxy is valid only while the result
it points into is alive.

The chain is `noexcept` only when the callbacks are nothrow-callable with the
payload type. A throwing callback propagates its exception through the stage;
the result itself is not modified.

### Move semantics

Construction from a branch and move assignment are `noexcept`; exceptions are
caught and recorded instead of being propagated. Moving in the exceptional
state shares the `std::exception_ptr`, so both objects refer to the same
exception. Moving in any other state does not consume the source either: the
source keeps its state, and its payload is left valid but unspecified.

The move assignment operator exposed by the class is constrained on
move-assignable `T` and `E`. A result whose payloads are not move-assignable
can still be move-constructed, but not move-assigned.

### Equality

`operator==` and `operator!=` compare the state first: results in different
states are never equal. Two ok results compare their `T` payloads, two error
results compare their `E` payloads, and two exceptional results compare their
`std::exception_ptr` values (so results that share an exception after a move
compare equal).

The operators are available only when the corresponding comparator is callable
for both payloads: `==` requires equality comparability and `!=` requires
inequality comparability. Neither operator is derived from the other, so a type
whose `==` and `!=` are not negations of each other keeps that asymmetry inside
the result as well.

### Scope

The class provides the state queries, checked unwrapping, the propagation
chain and equality. It does not provide monadic helpers such as `map`,
`and_then` or `value_or`; use the propagation chain or the unwrap functions.

---

<a id="简体中文"></a>

## 简体中文

### 概览

`cepo::result<T, E>` 在任意时刻只处于三种状态之一：

- **ok** —— 存活的是 `T`；
- **error** —— 存活的是 `E`；
- **exceptional** —— 存活的是 `std::exception_ptr`，既没有值也没有错误。

三种载荷共用一个 union，因此 `result` 不进行堆分配。它是只移动类型：复制构造
与复制赋值均被删除。

`result` 不能直接由 `T` 或 `E` 构造，只能由待定分支构造：

- `cepo::result_value<T>(args...)` 表示 ok 状态；
- `cepo::result_error<E>(args...)` 表示 error 状态。

分支要么持有载荷，要么持有阻止载荷构造的异常。把分支移动进 `result` 是最后
一步；如果这次移动抛出，`result` 会记录该异常并进入 exceptional 状态。

### 快速示例

```cpp
#include "cepo/result.hpp"
#include <cstdio>
#include <string>

cepo::result<int, std::string> parse(bool good)
{
	if (good)
		return cepo::result_value<int>(42);
	return cepo::result_error<std::string>("bad input");
}

int main()
{
	auto good = parse(true);
	if (good.is_ok())
		std::printf("value: %d\n", good.unwrap_value());

	auto bad = parse(false);
	if (bad.is_error())
		std::printf("error: %s\n", bad.unwrap_error().c_str());
}
```

### 约束

| 实体 | 要求 |
|---|---|
| `result<T, E>` | `T`、`E` 为对象类型（不能是引用、`void` 或函数），可移动构造，且析构函数不抛出 |
| `result<void, E>` | `E` 满足同样的要求；值参数还接受 `const void`、`volatile void` 与 `const volatile void` |
| `result_value<T>` | `T` 为对象类型、可移动构造、析构不抛出；存在 `result_value<void>` 及 cv-`void` 特化 |
| `result_error<E>` | `E` 为对象类型、可移动构造、析构不抛出；`result_error<void>` 非良构 |

移动构造函数可能抛出的 `T` 或 `E` 可能无法得到 ok 或 error 状态：分支到
`result` 的转移固定使用移动，这一步抛出时就会得到 exceptional 状态。只有移动
不抛出的类型才能保证值状态。

### 接口

| 成员 | 返回 | 说明 |
|---|---|---|
| `is_ok()` | `bool` | `noexcept` |
| `is_error()` | `bool` | `noexcept` |
| `is_exceptional()` | `bool` | `noexcept` |
| `unwrap_value()` | `T&` 或 `const T&` | 仅非 void 结果；状态不是 ok 时抛出 `bad_result_unwrap` |
| `unwrap_error()` | `const E&` | 状态不是 error 时抛出 `bad_result_unwrap` |
| `get_exception()` | `std::exception_ptr` | 非 exceptional 状态返回空指针 |
| `ok(callback)` | `result_when_error<E>` | 只在 ok 状态调用回调 |
| `ignore_ok()` | `result_when_error<E>` | 跳过 ok 状态，继续传播链 |
| `error(callback)` | `result_when_exceptional` | 只在 error 状态调用回调 |
| `ignore_error()` | `result_when_exceptional` | 跳过 error 状态，继续传播链 |
| `exceptional(callback)` | `void` | 只在 exceptional 状态调用回调 |
| `ignore_exceptional()` | `void` | 结束传播链，不调用任何回调 |

`ok` 与 `ignore_ok` 是 `result` 的成员；其余四个是上一阶段返回的代理的成员。
对 `result<void, E>`，ok 回调不接受参数。

### Exceptional 状态

exceptional 表示最近一次构造或赋值中有异常逃逸。它不是等待即可恢复的临时
状态：它会一直保持到对象被赋值或销毁。`get_exception()` 返回记录的
`std::exception_ptr`；需要原始异常对象时，用 `std::rethrow_exception` 重新抛出。

类本身只有 `unwrap_value()` 与 `unwrap_error()` 会抛出。它们抛出
`cepo::bad_result_unwrap`，其中带有 `cepo::bad_result_unwrap_reason`：

| 原因 | 抛出位置 |
|---|---|
| `unwrap_in_exceptional_state` | 任一 unwrap，状态为 exceptional 时 |
| `unwrap_value_in_error_state` | `unwrap_value()`，状态为 error 时 |
| `unwrap_error_in_ok_state` | `unwrap_error()`，状态为 ok 时 |

`bad_result_unwrap` 派生自 `std::exception`，因此除 `reason()` 外还可使用
`what()`。

### 传播链

传播链按 `ok -> error -> exceptional` 的顺序阅读。每个阶段把不归它处理的状态
原样转发，因此可以在任意位置处理：

```cpp
r.ok([](int& value) { /* 使用 value */ })
 .error([](const std::string& error) { /* 记录 error */ })
 .exceptional([](const std::exception_ptr& exception) {
     /* 检查或重新抛出 exception */
 });
```

`ignore_ok()` 与 `ignore_error()` 跳过对应回调并转发剩余状态；
`ignore_exceptional()` 结束传播链。除最后一阶段外，各阶段都带有
`CEPO_NODISCARD`，在宏生效的编译器上丢弃未完成的链会产生警告。

两个代理都是视图：它们持有指向来源 `result` 的指针，不可复制，成员函数都带
右值限定，应在产生它们的表达式中立即消费。即使保存下来，其有效期也只与来源
`result` 相同。

只有当回调对载荷类型满足 nothrow-callable 时，传播链才是 `noexcept`。会抛出的
回调会把异常传播出该阶段；`result` 本身不会被修改。

### 移动语义

从分支构造与移动赋值都是 `noexcept`：异常会被捕获并记录，而不是向外传播。
在 exceptional 状态移动会共享 `std::exception_ptr`，两个对象引用同一个异常。
在其他状态移动也不会消耗来源：来源保持原状态，其载荷处于有效但未指定的状态。

类提供的移动赋值要求 `T` 与 `E` 可移动赋值。载荷不可移动赋值的 `result` 仍可
移动构造，但不能移动赋值。

### 相等比较

`operator==` 与 `operator!=` 先比较状态：不同状态的两个结果永不相等。两个 ok
结果比较 `T` 载荷，两个 error 结果比较 `E` 载荷，两个 exceptional 结果比较
`std::exception_ptr`（因此移动后共享异常的两个结果相等）。

只有当对应比较器对两个载荷都可调用时，运算符才存在：`==` 要求可相等比较，
`!=` 要求可不等比较。两个运算符互不派生，因此当类型的 `==` 与 `!=` 不互为
否定时，这一不对称性会保留在 `result` 中。

### 范围

本类提供状态查询、带检查的解包、传播链与相等比较。它不提供 `map`、
`and_then`、`value_or` 等单子辅助函数；请使用传播链或解包函数。
