<h1 align="center">Contributing to CEPO</h1>

<p align="center">
Build, test and style rules for contributors<br>
面向贡献者的构建、测试与风格规范
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

### Scope

CEPO targets **C++11 exclusively**. Do not use C++14 or C++17 library features,
deduced return types, variable templates, `if constexpr`, structured bindings,
or other later-standard syntax. The project makes no compatibility promise for
later standards; the CI jobs compile with `-std=c++11`.

### Prerequisites

- A C++11 compiler (GCC, Clang, or MSVC)
- CMake 3.20 or later
- Lua 5.4
- A Unix-like shell for the test runner (`script/test.lua` uses `sh`, `ls`,
  `test` and a background `sleep`)

### Build

```sh
cmake -S . -B .build
cmake --build .build
```

The result is `libcepo.a`. To consume the working tree from another CMake
project, use `add_subdirectory` or `CEPO_CMAKE` as described in
[`README.md`](README.md).

### Tests

Run the whole suite from the repository root:

```sh
lua script/test.lua
```

Useful subsets:

```sh
lua script/test.lua --uresult
lua script/test.lua --uvariant --cbad_array_type --cbad_duplicate_types
```

The runner builds `test/gen_lib/libcepo.a` once, then configures, builds and
runs every selected item. `expect_compile_error=true` in `metadata.txt` turns a
build failure into a pass and never runs the executable. See
[`test/README.md`](test/README.md) for the full item format and result rules.

The runner is POSIX-oriented. On Windows, use MSYS2, Cygwin, WSL or a Linux
container.

### Standalone header check

Every public header must compile on its own. The CI job runs the equivalent of:

```sh
for header in $(find include/cepo -name '*.hpp' | sort); do
	printf '#include "%s"\nint main() { return 0; }\n' "${header#include/}" > /tmp/cepo_header.cpp
	"${CXX:-c++}" -std=c++11 -I include -fsyntax-only /tmp/cepo_header.cpp
done
```

This check catches missing includes and parse errors that a larger translation
unit might hide. Run it after adding or moving a header.

### Style

- Keep the license header at the top of every new file:
  ```cpp
  //Copyright (c) 2026 CB604BL
  //CEPO - C++ Eleven Patches Open-source
  ```
- Use an include guard named after the path, for example
  `CEPO_VARIANT_HAS_UNIQUE_TYPES_HPP`.
- Indent with tabs; place opening braces on their own line (Allman style).
- Prefer the alternative tokens `not`, `and`, `or` over `!`, `&&`, `||`, as the
  surrounding code does.
- Public names live in `cepo`; implementation details live in `cepo::impl`.
- Include what you use. A public header must not depend on another header being
  included first.
- New library code should build without warnings under
  `-Wall -Wextra -pedantic-errors`. Test code may carry its own warnings.
- Keep `noexcept`, `const`, ref-qualifiers and SFINAE constraints consistent
  with the existing components. Do not widen an interface by accident.

### Adding a component

Create the header with the generator so the guard and directory layout match
the rest of the project:

```sh
lua script/make_header.lua result/new_component.hpp
```

Then add the implementation, a test item, and a row in the components table in
[`README.md`](README.md) when the component is public. If the new header is
included by a top-level header, verify that both the new header and the
top-level header compile standalone.

### Adding a test item

Use the generator; item directories are owned by `make_test_item.lua` and
`remove_test_item.lua`:

```sh
lua script/make_test_item.lua variant.unique_types
lua script/remove_test_item.lua variant.unique_types
```

One item contains exactly one `test.cpp`. Add `metadata.txt` only when the
defaults are wrong:

```text
expect_compile_error=true
timeout=5000
```

Compile-error items should fail for the intended reason. When adding a
constraint, write a small program that exercises only that constraint and
confirm the diagnostic names it, rather than an unrelated parse error.

### Continuous integration

The workflow in [`.github/workflows/ci.yml`](.github/workflows/ci.yml) runs on
Linux with GCC and Clang. It executes `lua5.4 script/test.lua` and the
standalone header check above. Pull requests should pass both before review.

### Pull requests

- Describe the behavior being changed and the reason.
- Keep unrelated refactors out of the same change.
- Add or update a test item for every behavior change.
- Update the relevant document when the public interface changes.
- Confirm that the change targets C++11 and does not add new warnings.

### Reporting bugs

Include the compiler and its version, the operating system, the C++ standard
mode, the CEPO revision, and a minimal reproduction. For compile failures,
include the first complete diagnostic; for runtime failures, include the
smallest program that still fails.

## 简体中文

### 范围

CEPO **仅面向 C++11**。不要使用 C++14 或 C++17 的库特性、返回类型推导、变量
模板、`if constexpr`、结构化绑定或其他更高标准的语法。项目不对更高标准作
兼容承诺；CI 使用 `-std=c++11` 编译。

### 环境要求

- 支持 C++11 的编译器（GCC、Clang 或 MSVC）
- CMake 3.20 或更高版本
- Lua 5.4
- 运行测试所需的 Unix-like shell（`script/test.lua` 使用 `sh`、`ls`、`test`
  以及后台 `sleep`）

### 构建

```sh
cmake -S . -B .build
cmake --build .build
```

产物为 `libcepo.a`。若要在其他 CMake 工程中接入工作区，可使用
[`README.md`](README.md) 中描述的 `add_subdirectory` 或 `CEPO_CMAKE`。

### 测试

在仓库根目录运行完整测试套件：

```sh
lua script/test.lua
```

常用子集：

```sh
lua script/test.lua --uresult
lua script/test.lua --uvariant --cbad_array_type --cbad_duplicate_types
```

运行器先构建一次 `test/gen_lib/libcepo.a`，再逐个配置、构建并运行选中的测试项。
`metadata.txt` 中的 `expect_compile_error=true` 会把构建失败记为通过，且不会
运行可执行文件。完整的测试项格式与结果规则见
[`test/README.md`](test/README.md)。

运行器偏向 POSIX 环境。Windows 上请使用 MSYS2、Cygwin、WSL 或 Linux 容器。

### 头文件自包含检查

每个公开头文件都必须能单独编译。CI 执行与下面等价的检查：

```sh
for header in $(find include/cepo -name '*.hpp' | sort); do
	printf '#include "%s"\nint main() { return 0; }\n' "${header#include/}" > /tmp/cepo_header.cpp
	"${CXX:-c++}" -std=c++11 -I include -fsyntax-only /tmp/cepo_header.cpp
done
```

该检查能发现被更大翻译单元掩盖的缺失 include 与解析错误。新增或移动头文件后
请运行一次。

### 代码风格

- 新文件顶部保留许可证头：
  ```cpp
  //Copyright (c) 2026 CB604BL
  //CEPO - C++ Eleven Patches Open-source
  ```
- include guard 按路径命名，例如 `CEPO_VARIANT_HAS_UNIQUE_TYPES_HPP`。
- 使用制表符缩进；左花括号独占一行（Allman 风格）。
- 与周围代码一致，优先使用 `not`、`and`、`or`，而不是 `!`、`&&`、`||`。
- 公开名称位于 `cepo`，实现细节位于 `cepo::impl`。
- 用到什么就包含什么。公开头文件不得依赖调用方先包含另一个头文件。
- 新增库代码应在 `-Wall -Wextra -pedantic-errors` 下无警告。测试代码可以有
  自己的警告。
- `noexcept`、`const`、引用限定与 SFINAE 约束应与现有组件保持一致，不要
  无意中放宽接口。

### 新增组件

使用生成器创建头文件，以保证 guard 与目录布局一致：

```sh
lua script/make_header.lua result/new_component.hpp
```

随后补充实现、测试项；若组件是公开的，还要在
[`README.md`](README.md) 的组件表中增加一行。若新头文件被顶层头文件包含，
请分别验证新头文件与顶层头文件都能自包含编译。

### 新增测试项

使用生成器；测试项目录由 `make_test_item.lua` 与 `remove_test_item.lua` 管理：

```sh
lua script/make_test_item.lua variant.unique_types
lua script/remove_test_item.lua variant.unique_types
```

一个测试项只包含一个 `test.cpp`。仅当默认值不适用时才添加 `metadata.txt`：

```text
expect_compile_error=true
timeout=5000
```

编译失败项应当因预期原因失败。新增约束时，写一个只触发该约束的小程序，并确认
诊断指向该约束，而不是一个无关的解析错误。

### 持续集成

[`.github/workflows/ci.yml`](.github/workflows/ci.yml) 在 Linux 上使用 GCC 与
Clang 运行：执行 `lua5.4 script/test.lua`，并运行上述头文件自包含检查。合并请求
在评审前应通过这两项检查。

### 合并请求

- 说明被修改的行为及其原因。
- 不要把无关重构混进同一个变更。
- 每个行为变更都应新增或更新测试项。
- 公开接口变化时同步更新相关文档。
- 确认变更仅面向 C++11，且没有引入新警告。

### 报告缺陷

请提供编译器及其版本、操作系统、C++ 标准模式、CEPO 版本，以及最小复现。编译
失败请附上第一条完整诊断；运行失败请附上仍能复现的最小程序。
