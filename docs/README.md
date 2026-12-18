<h1 align="center">CEPO documentation</h1>

<p align="center">
Guides and references for CEPO<br>
CEPO 的指南与参考
</p>

<p align="center">
  <a href="#english">English</a> · <a href="#简体中文">简体中文</a>
</p>

---

<a id="english"></a>

## English

| Document | Contents |
|---|---|
| [`result.md`](result.md) | `cepo::result`: states, construction, unwrapping, propagation chain, equality |
| [`variant.md`](variant.md) | `cepo::variant`: constraints, construction and assignment, special members, payload access, `visit`, `emplace`, `swap`, deviations |
| [`optional.md`](optional.md) | `cepo::optional`: constraints, construction and assignment, observers, `emplace`/`reset`, `swap`, comparisons, `make_optional`, limitations |
| [`callable.md`](callable.md) | `cepo/callable`: `call`, call categories, `callable_traits`, `callable_traits_of`, `arg_list`/`try_at`, `call_result`, `is_callable`, `is_nothrow_callable`, limitations |
| [`make_unique.md`](make_unique.md) | `cepo::make_unique`: object form, unbounded and bounded arrays, multi-dimensional arrays, constraints, limitations |
| [`utility.md`](utility.md) | `cepo/utility`: `nil_type`, `priority_tag`, `as_const`, `always_false`, `void_t`, `type_pack`, `index_sequence` |
| [`../README.md`](../README.md) | Project overview, components, installation, CMake usage |
| [`../CONTRIBUTING.md`](../CONTRIBUTING.md) | Build, test and style rules for contributors |
| [`../CHANGELOG.md`](../CHANGELOG.md) | Change history |
| [`../test/README.md`](../test/README.md) | Test layout, `metadata.txt`, runner semantics |
| [`../script/README.md`](../script/README.md) | Developer scripts |
| [`../install/README.md`](../install/README.md) | Installation scripts and `CEPO_CMAKE` |

The public headers are the API reference. Every public header starts with a
comment block describing its contract; the six guides above cover the
components with the largest public surface. Implementation headers under
`cepo/result/`, `cepo/variant/` and `cepo/optional/` are not part of the public
interface - include `cepo/result.hpp`, `cepo/variant.hpp` and
`cepo/optional.hpp` instead. Within `cepo/callable/`, `call_category_macros.hpp`, `t_tags.hpp`,
`has_unique_call_operator.hpp` and `has_unoverloaded_operator.hpp` are
implementation details; use the other callable headers listed in
[`callable.md`](callable.md). `cepo/utility/void_t.hpp` and
`cepo/utility/type_pack.hpp` are public utility headers.

## 简体中文

| 文档 | 内容 |
|---|---|
| [`result.md`](result.md) | `cepo::result`：状态、构造、解包、传播链、相等比较 |
| [`variant.md`](variant.md) | `cepo::variant`：约束、构造与赋值、特殊成员函数、载荷访问、`visit`、`emplace`、`swap`、偏离项 |
| [`optional.md`](optional.md) | `cepo::optional`：约束、构造与赋值、观察器、`emplace`/`reset`、`swap`、比较、`make_optional`、限制 |
| [`callable.md`](callable.md) | `cepo/callable`：`call`、调用类别、`callable_traits`、`callable_traits_of`、`arg_list`/`try_at`、`call_result`、`is_callable`、`is_nothrow_callable`、限制 |
| [`make_unique.md`](make_unique.md) | `cepo::make_unique`：对象形式、无界/定长数组、多维数组、约束与限制 |
| [`utility.md`](utility.md) | `cepo/utility`：`nil_type`、`priority_tag`、`as_const`、`always_false`、`void_t`、`type_pack`、`index_sequence` |
| [`../README.md`](../README.md) | 项目概览、组件、安装、CMake 用法 |
| [`../CONTRIBUTING.md`](../CONTRIBUTING.md) | 构建、测试与代码风格规范 |
| [`../CHANGELOG.md`](../CHANGELOG.md) | 变更记录 |
| [`../test/README.md`](../test/README.md) | 测试布局、`metadata.txt`、运行器语义 |
| [`../script/README.md`](../script/README.md) | 开发脚本 |
| [`../install/README.md`](../install/README.md) | 安装脚本与 `CEPO_CMAKE` |

公开头文件本身就是 API 参考：每个公开头文件开头都有一段说明其契约的注释。上面的
六份指南覆盖公开接口最大的六个组件。`cepo/result/`、`cepo/variant/` 与
`cepo/optional/` 下的实现头文件不属于公开接口，请直接包含 `cepo/result.hpp`、
`cepo/variant.hpp` 与 `cepo/optional.hpp`。在 `cepo/callable/` 中，`call_category_macros.hpp`、`t_tags.hpp`、
`has_unique_call_operator.hpp` 与 `has_unoverloaded_operator.hpp` 属于实现细节；
请使用 [`callable.md`](callable.md) 列出的其余可调用对象头文件。
`cepo/utility/void_t.hpp` 与 `cepo/utility/type_pack.hpp` 是公开工具头文件。
