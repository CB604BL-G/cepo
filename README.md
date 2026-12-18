<h1 align="center">CEPO</h1>

<p align="center">
Patches for C++11, and more than just patches<br>
为C++11打造的补丁，但不仅仅是补丁
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

&emsp;&emsp;**CEPO**, short for **C++ Eleven Patches Open-source**, provides components that are implementable in C++11 yet absent from the standard—covering **new-standard components** (e.g., `cepo::make_unique`) and **extended-feature components** (e.g., `cepo::callable_traits`). CEPO targets C++11 exclusively and makes no guarantee of compatibility with later standards. For components that have a counterpart in the standard library, CEPO does not guarantee identical behavior.

### Components

| Header | Component | Description |
|---|---|---|
| [`cepo/result.hpp`](include/cepo/result.hpp) | `cepo::result<T, E>` | Move-only three-state result: ok, error, exceptional; checked unwrapping and a propagation chain |
| [`cepo/variant.hpp`](include/cepo/variant.hpp) | `cepo::variant<Ts...>` | Tagged union with constrained construction, assignment, special members, checked access, single-variant `visit`, `emplace` and `swap` |
| [`cepo/optional.hpp`](include/cepo/optional.hpp) | `cepo::optional<T>` | Disengaged/engaged value with constrained construction, observers, `emplace`/`reset`/`swap`, comparisons and `make_optional` |
| [`cepo/defer.hpp`](include/cepo/defer.hpp) | `CEPO_DEFER` | Scope-exit callback; several in one scope run in reverse order |
| [`cepo/source_location.hpp`](include/cepo/source_location.hpp) | `cepo::anywhere_source_location`, `cepo::function_source_location` | File, line and optional function name captured at the call site |
| [`cepo/memory/make_unique.hpp`](include/cepo/memory/make_unique.hpp) | `cepo::make_unique` | `std::make_unique` for C++11, including bounded and multi-dimensional arrays |
| [`cepo/callable/`](include/cepo/callable/) | `callable_traits`, `callable_traits_of`, `arg_list`, `try_at`, `call_result`, `is_callable`, `is_nothrow_callable`, `call` | Callable introspection and invocation with three call categories |
| [`cepo/type_traits/`](include/cepo/type_traits/) | traits | `conjunction`, `disjunction`, `negation`, `remove_cvref` and array / bool-testable traits |
| [`cepo/comparator/`](include/cepo/comparator/) | comparators | `equal_to`, `not_equal_to`, `less`, `less_equal`, `greater`, `greater_equal` |
| [`cepo/utility/`](include/cepo/utility/) | utilities | `nil_type`, `priority_tag`, `as_const`, `always_false`, `void_t`, `type_pack`, `index_sequence` |

`cepo::result` is not a drop-in `std::expected`, `cepo::variant` is not a
drop-in `std::variant`, and `cepo::optional` is not a drop-in `std::optional`;
all three are constrained C++11 building blocks. `cepo::variant` provides
checked payload access, single-variant `visit`, `emplace` and `swap`, but no
comparison operators or multi-variant `visit`. `cepo::optional` provides
checked access, `emplace`/`reset`/`swap`, comparisons and `make_optional`, but
no monadic operations. Callable introspection and invocation are documented
in [`docs/callable.md`](docs/callable.md). `make_unique` and its array forms are
described in [`docs/make_unique.md`](docs/make_unique.md), and the shared
building blocks in [`docs/utility.md`](docs/utility.md). Their exact contracts
are documented in [`docs/result.md`](docs/result.md),
[`docs/variant.md`](docs/variant.md) and [`docs/optional.md`](docs/optional.md).

### Documentation

- [`docs/`](docs/README.md): documentation index and component guides.
- [`CONTRIBUTING.md`](CONTRIBUTING.md): build, test, style and pull-request rules.
- [`CHANGELOG.md`](CHANGELOG.md): notable changes.
- [`test/README.md`](test/README.md): test layout and runner semantics.
- [`script/README.md`](script/README.md): developer scripts.

### Requirements

- Lua 5.4 (recommended)
- CMake 3.20 or later, required to consume `lib.cmake`
- A Unix-like system (Linux, macOS, Android/Termux) or Windows

### Installation

The installation scripts are located in [`install/`](install/README.md).
`unix.lua` and `windows.lua` copy the headers, the sources, the CMake entry
points and `LICENSE` into a specified directory. The interaction and the exit
codes are documented in [`install/README.md`](install/README.md).

### Usage from CMake

A downstream project includes `lib.cmake` through `CEPO_CMAKE`:

```cmake
cmake_minimum_required(VERSION 3.20)
project(my_app LANGUAGES CXX)

include("$ENV{CEPO_CMAKE}")

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE cepo::cepo)
```

`lib.cmake` calls `add_subdirectory` on the CEPO source tree with `EXCLUDE_FROM_ALL` and defines the alias target `cepo::cepo`. Its first statement, `if(TARGET cepo::cepo) return()`, makes additional inclusions in the same project no-ops.

An installed copy and a plain clone both retain the full source tree, so they can reference it directly instead:

```cmake
add_subdirectory(/path/to/cepo cepo_build EXCLUDE_FROM_ALL)
target_link_libraries(my_app PRIVATE cepo::cepo)
```

### Building

```sh
cmake -S . -B .build
cmake --build .build
```

The result is `libcepo.a`. Run the test suite from the repository root:

```sh
lua script/test.lua
```

The test workflow is described in [test/README.md](test/README.md), the
developer scripts (test runner, item generator, public header generator) in
[script/README.md](script/README.md), and the contribution rules in
[CONTRIBUTING.md](CONTRIBUTING.md).

### Continuous integration

The workflow in [`.github/workflows/ci.yml`](.github/workflows/ci.yml) runs the
full test suite on Linux with GCC and Clang, then compiles every public header
as a standalone translation unit.

Referenced third-party projects are recorded in
[`THIRD_PART_LICENCES/`](THIRD_PART_LICENCES/), one file per project.

---

<a id="简体中文"></a>

## 简体中文

&emsp;&emsp;**CEPO**，全称为 **C++ Eleven Patches Open-source**，为 C++11 提供一批“C++11 能实现、但标准未包含”的组件，包括**新标准组件**（如 `cepo::make_unique`）和**扩展特性组件**（如 `cepo::callable_traits`）。CEPO 仅面向 C++11，对更高版本标准的兼容性不作保证；对于标准库中已有对应实现的组件，CEPO 不保证其行为与标准库完全一致。

### 组件

| 头文件 | 组件 | 说明 |
|---|---|---|
| [`cepo/result.hpp`](include/cepo/result.hpp) | `cepo::result<T, E>` | 只移动的三态结果：ok、error、exceptional；带检查的解包与传播链 |
| [`cepo/variant.hpp`](include/cepo/variant.hpp) | `cepo::variant<Ts...>` | 标签联合体，构造、赋值与特殊成员函数受约束，并提供带检查访问、单 variant `visit`、`emplace` 与 `swap` |
| [`cepo/optional.hpp`](include/cepo/optional.hpp) | `cepo::optional<T>` | 可未参与/已参与的值，构造受约束，提供观察器、`emplace`/`reset`/`swap`、比较与 `make_optional` |
| [`cepo/defer.hpp`](include/cepo/defer.hpp) | `CEPO_DEFER` | 作用域退出回调；同一作用域内的多个回调按逆序执行 |
| [`cepo/source_location.hpp`](include/cepo/source_location.hpp) | `cepo::anywhere_source_location`、`cepo::function_source_location` | 在调用点捕获文件、行号，可选捕获函数名 |
| [`cepo/memory/make_unique.hpp`](include/cepo/memory/make_unique.hpp) | `cepo::make_unique` | C++11 版的 `std::make_unique`，支持定长与多维数组 |
| [`cepo/callable/`](include/cepo/callable/) | `callable_traits`、`callable_traits_of`、`arg_list`、`try_at`、`call_result`、`is_callable`、`is_nothrow_callable`、`call` | 可调用对象自省与三种调用类别的一次调用 |
| [`cepo/type_traits/`](include/cepo/type_traits/) | 类型特征 | `conjunction`、`disjunction`、`negation`、`remove_cvref` 以及数组、布尔可测试性等特征 |
| [`cepo/comparator/`](include/cepo/comparator/) | 比较器 | `equal_to`、`not_equal_to`、`less`、`less_equal`、`greater`、`greater_equal` |
| [`cepo/utility/`](include/cepo/utility/) | 工具 | `nil_type`、`priority_tag`、`as_const`、`always_false`、`void_t`、`type_pack`、`index_sequence` |

`cepo::result` 不是 `std::expected` 的完全替代品，`cepo::variant` 也不是
`std::variant` 的完全替代品，`cepo::optional` 同样不是 `std::optional` 的完全
替代品；三者都是受约束的 C++11 构件。`cepo::variant` 提供带检查的载荷访问、
单 variant 的 `visit`、`emplace` 与 `swap`，但没有比较运算符与多 variant 的
`visit`。`cepo::optional` 提供带检查访问、`emplace`/`reset`/`swap`、比较与
`make_optional`，但没有单子操作。可调用对象自省与调用见
[`docs/callable.md`](docs/callable.md)。`make_unique` 及其数组形式见
[`docs/make_unique.md`](docs/make_unique.md)，共用构件见
[`docs/utility.md`](docs/utility.md)。完整契约见 [`docs/result.md`](docs/result.md)、
[`docs/variant.md`](docs/variant.md) 与 [`docs/optional.md`](docs/optional.md)。

### 文档

- [`docs/`](docs/README.md)：文档索引与组件指南。
- [`CONTRIBUTING.md`](CONTRIBUTING.md)：构建、测试、风格与合并请求规范。
- [`CHANGELOG.md`](CHANGELOG.md)：重要变更记录。
- [`test/README.md`](test/README.md)：测试布局与运行器语义。
- [`script/README.md`](script/README.md)：开发脚本。

### 环境要求

- Lua 5.4（推荐）
- CMake 3.20 或更高版本，接入 `lib.cmake` 时必需
- Unix-like 系统（Linux、macOS、Android/Termux）或 Windows

### 安装

安装脚本位于 [`install/`](install/README.md)。`unix.lua` 与 `windows.lua` 将头
文件、源文件、CMake 入口与 `LICENSE` 复制到指定目录。交互流程与退出码见
[`install/README.md`](install/README.md)。

### 在 CMake 中使用

下游项目通过 `CEPO_CMAKE` 接入 `lib.cmake`：

```cmake
cmake_minimum_required(VERSION 3.20)
project(my_app LANGUAGES CXX)

include("$ENV{CEPO_CMAKE}")

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE cepo::cepo)
```

`lib.cmake` 以 `EXCLUDE_FROM_ALL` 方式对 CEPO 源码目录调用 `add_subdirectory`，并定义别名目标 `cepo::cepo`。其首条语句 `if(TARGET cepo::cepo) return()` 使同一工程中的重复接入不产生额外效果。

脚本安装的副本与直接克隆的仓库都保有完整源码树，因此也可以不经过环境变量，直接引用源码目录：

```cmake
add_subdirectory(/path/to/cepo cepo_build EXCLUDE_FROM_ALL)
target_link_libraries(my_app PRIVATE cepo::cepo)
```

### 构建

```sh
cmake -S . -B .build
cmake --build .build
```

产物为 `libcepo.a`。在仓库根目录运行测试套件：

```sh
lua script/test.lua
```

测试流程见 [test/README.md](test/README.md)，开发脚本（测试运行器、测试项生成器、
公开头文件生成器）见 [script/README.md](script/README.md)，贡献规范见
[CONTRIBUTING.md](CONTRIBUTING.md)。

### 持续集成

[`.github/workflows/ci.yml`](.github/workflows/ci.yml) 在 Linux 上分别使用 GCC
与 Clang 运行完整测试套件，并将每个公开头文件作为独立翻译单元编译。

引用的第三方项目记录在 [`THIRD_PART_LICENCES/`](THIRD_PART_LICENCES/)
目录下，每个项目一个文件。
