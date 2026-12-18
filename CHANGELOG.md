# Changelog

All notable changes to CEPO are documented in this file. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Added

- Component guides for `cepo::result` (`docs/result.md`) and `cepo::variant`
  (`docs/variant.md`).
- `CONTRIBUTING.md`, this changelog, `.editorconfig`, `.gitattributes`, and
  GitHub pull-request and bug-report templates.
- Compile-error test items for array alternatives
  (`variant/bad_array_type`) and duplicate alternatives
  (`variant/bad_duplicate_types`).
- `cepo::variant` payload access and visitation: `bad_variant_access`,
  `get<I>`/`get<T>`, `get_if<I>`/`get_if<T>`, `holds_alternative`,
  `variant_size`, `variant_alternative`, single-variant `visit`, `emplace`
  and `swap` (member and free). The `bad_variant_access` implementation is
  built as part of `libcepo.a`.
- Runtime test items `variant/access`, `variant/visit`, `variant/emplace` and
  `variant/swap`, plus compile-error items for invalid `get`, `get_if`,
  `holds_alternative`, `emplace`, `visit` and `swap` uses.
- A Linux CI workflow running the full test suite with GCC and Clang, followed
  by a standalone compilation check for every public header.
- `cepo::optional<T>`: disengaged/engaged storage with constrained construction
  and assignment, observers (`has_value`, explicit `operator bool`, `value`,
  `value_or`, `operator*`, `operator->`), `emplace`/`reset`, member and free
  `swap`, all six comparisons, `make_optional`, and `bad_optional_access`.
  `bad_optional_access` is built as part of `libcepo.a`.
- Runtime test items `optional/construct`, `assign`, `observers`,
  `emplace_reset`, `swap`, `compare`, `make_optional`, `exceptions` and
  `constraints`, plus compile-error items for invalid types, construction,
  assignment, `emplace`, `value_or`, comparison, `swap` and `make_optional`.
- A component guide for `cepo::optional` (`docs/optional.md`).
- Callable introspection improvements: `callable_traits_of`, SFINAE-friendly
  `arg_list::try_at`, and a `call_result` interface that reports `value` and
  uses a void sentinel for non-callable expressions.
- Runtime test items `callable/call`, `traits`, `arg_list`, `call_result`,
  `is_callable` and `is_nothrow_callable`, plus compile-error items for invalid
  `at`, `arg_type_at`, `callable_traits` and `call` uses.
- A component guide for `cepo/callable` (`docs/callable.md`).
- Runtime item `memory/make_unique` and compile-error items for invalid object
  construction, bounded-array arguments and non-default-constructible array
  elements.
- A component guide for `cepo::make_unique` (`docs/make_unique.md`).
- `cepo::index_sequence` family: `integer_sequence`, `index_sequence`,
  `make_index_sequence`, `make_integer_sequence` and `index_sequence_for` for
  C++11.
- Runtime item `utility/index_sequence` and compile-error item
  `utility/bad_integer_sequence`.
- A component guide for `cepo/utility` (`docs/utility.md`), covering all
  utility headers including upstream `void_t` and `type_pack`.

### Changed

- The root `README.md` now lists the public components, the project layout, and
  links to the documentation; the `variant` entries now describe its checked
  access, single-variant `visit`, `emplace` and `swap` support.
- `docs/variant.md` now documents the payload access, visitation, `emplace` and
  `swap` contracts, the `bad_variant_access` exception, noexcept propagation
  and the remaining limitations (no comparison operators or multi-variant
  `visit`).
- `docs/README.md` now lists the expanded `variant` guide and the new
  `optional` guide.
- `test/quick_test/main.cpp` now uses `12L` instead of `12UL`. The old literal
  was rejected by the intended narrowing filter and kept the scratch check from
  compiling.
- The root `README.md` now lists `cepo::optional` among the public components
  and links to its guide; the `cepo/callable` entry now lists its full public
  surface and links to `docs/callable.md`.
- `docs/README.md` now lists five component guides, including `callable.md`
  and `make_unique.md`.
- The root `README.md` now links to `docs/make_unique.md` and
  `docs/utility.md`, and lists `cepo/utility/index_sequence.hpp`.
- `docs/README.md` now lists six component guides, including `utility.md`.

### Fixed

- `cepo::result` no longer spells explicit destructor calls as
  `area.exception_ptr.~decltype(area.exception_ptr)()`. GCC rejects that form,
  which prevented every result user from compiling. The three call sites now
  use a local `using exception_ptr_type = std::exception_ptr;` alias.
- `cepo::variant` now rejects array alternatives at type formation. Such
  alternatives passed `std::is_object` and could be destructible, but produced a
  variant that could be default-constructed and not copied.
- `cepo::variant` now rejects duplicate alternatives at type formation instead
  of failing later when an assignment tried to choose between them.
- `cepo::optional::value_or` now defaults its template parameter to
  `remove_cv_t<T>`, so `.value_or({})` is available. A valueless underlying
  variant reads as disengaged, and `emplace`, `reset` and assignment recover
  from it.
- `cepo::optional::swap` is emplace-driven and guards self-swap, so a throwing
  cross-state move cannot destroy the engaged source; the destructor is
  unconditionally `noexcept` and comparisons use CEPO comparators with
  conditional `noexcept`.
- `cepo::arg_list::try_at` resolves the old TODO: out-of-range indices no
  longer trigger a static assertion in detection idioms. `call_result` is now
  SFINAE-friendly for non-callable expressions instead of exposing no `type`.
- `cepo::callable_traits` is realigned with upstream: it is SFINAE-friendly,
  uses `cepo::type_pack` for `fixed_arg_types`, and detects a unique
  `operator()` through `has_unique_call_operator`. `callable_traits_of` is kept
  on top of that design. Upstream-only headers and test items (`void_t`,
  `type_pack`, `has_unique_call_operator`, callable trait tests) are restored.

---

## 简体中文

本文件记录 CEPO 的重要变更。格式遵循
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/)。

## [未发布]

### 新增

- `cepo::result`（`docs/result.md`）与 `cepo::variant`（`docs/variant.md`）的
  组件指南。
- `CONTRIBUTING.md`、本变更记录、`.editorconfig`、`.gitattributes`，以及
  GitHub 合并请求与缺陷报告模板。
- 针对数组替代类型（`variant/bad_array_type`）与重复替代类型
  （`variant/bad_duplicate_types`）的编译失败测试项。
- `cepo::variant` 的载荷访问与访问者机制：`bad_variant_access`、
  `get<I>`/`get<T>`、`get_if<I>`/`get_if<T>`、`holds_alternative`、
  `variant_size`、`variant_alternative`、单 variant 版 `visit`、`emplace`
  以及 `swap`（成员与自由函数）。`bad_variant_access` 的实现已加入
  `libcepo.a` 的构建。
- 运行时测试项 `variant/access`、`variant/visit`、`variant/emplace` 与
  `variant/swap`，以及针对非法 `get`、`get_if`、`holds_alternative`、
  `emplace`、`visit`、`swap` 用法的编译失败测试项。
- Linux CI 工作流：使用 GCC 与 Clang 运行完整测试套件，随后对每个公开头文件
  执行独立编译检查。
- `cepo::optional<T>`：未参与/已参与存储，构造与赋值受约束，提供观察器
  （`has_value`、显式 `operator bool`、`value`、`value_or`、`operator*`、
  `operator->`）、`emplace`/`reset`、成员与自由 `swap`、六个比较运算符、
  `make_optional` 以及 `bad_optional_access`。`bad_optional_access` 的实现已
  加入 `libcepo.a` 的构建。
- 运行时测试项 `optional/construct`、`assign`、`observers`、`emplace_reset`、
  `swap`、`compare`、`make_optional`、`exceptions` 与 `constraints`，以及针对
  非法类型、构造、赋值、`emplace`、`value_or`、比较、`swap` 与
  `make_optional` 的编译失败测试项。
- `cepo::optional` 组件指南（`docs/optional.md`）。
- 可调用对象自省增强：`callable_traits_of`、支持 SFINAE 探测的
  `arg_list::try_at`，以及为不可调用表达式提供 `value` 与 void 哨兵类型的
  `call_result` 接口。
- 运行时测试项 `callable/call`、`traits`、`arg_list`、`call_result`、
  `is_callable` 与 `is_nothrow_callable`，以及针对非法 `at`、`arg_type_at`、
  `callable_traits` 与 `call` 用法的编译失败测试项。
- `cepo/callable` 组件指南（`docs/callable.md`）。
- 运行时测试项 `memory/make_unique`，以及针对非法对象构造、定长数组实参与非
  默认构造数组元素的编译失败测试项。
- `cepo::make_unique` 组件指南（`docs/make_unique.md`）。
- `cepo::index_sequence` 系列：`integer_sequence`、`index_sequence`、
  `make_index_sequence`、`make_integer_sequence` 与 `index_sequence_for`，用于
  C++11。
- 运行时测试项 `utility/index_sequence` 与编译失败项
  `utility/bad_integer_sequence`。
- `cepo/utility` 组件指南（`docs/utility.md`），覆盖所有工具头文件，包括上游的
  `void_t` 与 `type_pack`。

### 变更

- 根 `README.md` 现在列出公开组件、项目布局，并链接到文档；`variant` 条目
  已更新为包含带检查访问、单 variant `visit`、`emplace` 与 `swap` 的说明。
- `docs/variant.md` 现在记录载荷访问、访问者调用、`emplace` 与 `swap` 的
  契约、`bad_variant_access` 异常、`noexcept` 传播以及当前限制（尚无比较
  运算符与多 variant `visit`）。
- `docs/README.md` 更新了 `variant` 指南的内容概要，并加入新的 `optional`
  指南。
- `test/quick_test/main.cpp` 由 `12UL` 改为 `12L`。旧字面量会被预期的窄化
  过滤拒绝，导致草稿检查无法编译。
- 根 `README.md` 将 `cepo::optional` 列入公开组件并链接到其指南；`cepo/callable`
  条目现在列出完整公开接口并链接到 `docs/callable.md`。
- `docs/README.md` 现在列出五份组件指南，包括 `callable.md` 与
  `make_unique.md`。
- 根 `README.md` 现在链接到 `docs/make_unique.md` 与 `docs/utility.md`，并列出
  `cepo/utility/index_sequence.hpp`。
- `docs/README.md` 现在列出六份组件指南，包括 `utility.md`。

### 修复

- `cepo::result` 不再使用
  `area.exception_ptr.~decltype(area.exception_ptr)()` 形式的显式析构调用。
  GCC 拒绝该形式，导致所有 result 使用者无法编译。三处调用改为局部
  `using exception_ptr_type = std::exception_ptr;` 别名。
- `cepo::variant` 现在在形成类型时拒绝数组替代类型。此类替代类型能通过
  `std::is_object`，也可能可析构，但会产生一个能默认构造却不能复制的 variant。
- `cepo::variant` 现在在形成类型时拒绝重复替代类型，而不是等到赋值时需要在
  两者之间选择才报错。
- `cepo::optional::value_or` 现在将模板参数默认设为 `remove_cv_t<T>`，从而
  支持 `.value_or({})`。底层 variant 无值时表现为未参与，并可通过
  `emplace`、`reset` 或赋值恢复。
- `cepo::optional::swap` 改为由 emplace 驱动并加入自交换保护，跨状态移动抛出
  时不会销毁仍参与的源；析构无条件为 `noexcept`，比较使用 CEPO 比较器并按条件
  声明 `noexcept`。
- `cepo::arg_list::try_at` 完成了原有的 TODO：越界下标不再在探测惯用法中触发
  静态断言。`call_result` 对不可调用表达式改为 SFINAE 友好，而不是完全没有
  `type` 成员。
- `cepo::callable_traits` 已与上游重新对齐：它现在是 SFINAE 友好的，使用
  `cepo::type_pack` 保存 `fixed_arg_types`，并通过 `has_unique_call_operator`
  检测唯一 `operator()`；`callable_traits_of` 保留在该设计之上。上游独有的
  头文件与测试项（`void_t`、`type_pack`、`has_unique_call_operator` 及 callable
  traits 测试）已恢复。
