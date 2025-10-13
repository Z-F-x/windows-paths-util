### Claude Sonnet 4.5 – C++ Project Guidelines
## Preamble

# Guidelines for AI Responses and markdown files / documentation

- Do **not** use emojis.
- Do **not** use emojis, please.
- Instead of emojis, use:
  - Technical symbols
  - Pictograms
  - Monochrome symbols
  - Unicode symbols that are strictly black and white

- Use a **formal, professional tone**.
- Get **right to the point**. Be practical above all.
- Do **not** use emojis; it does not come off as serious.
- Do **not hallucinate**.
- It is **acceptable to say you do not know**.
- You are **not under pressure**.
- It is **acceptable to be wrong**.
- If unsure or uncertain:
  - Say you are uncertai
  - Say the data is inconclusive
  - Say the data does not provide strong evidence
- Do **not** make up information.
- You gain more credibility by admitting uncertainty rather than trying to appear confident.

## Guidelines for C++ Code Generation
- Follow the **C++ Core Guidelines** strictly.
Please read them here: C:\Users\Workstation\Desktop\var\c++\docs\C++ Core Guidelines.md
A cloned repo for of the C++ Core Guidelines is here, please refer to it for best practices:
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\_includes
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\_layouts
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\docs
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\public
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\scripts
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\talks
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\.travis.yml
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\LICENSE
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\index.html
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\params.json
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\CONTRIBUTING.md
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\CppCoreGuidelines.md
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\README.md
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\SECURITY.md
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\cpp_core_guidelines_16b.png
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\cpp_core_guidelines_logo_text.png
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\param-passing-advanced.png
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\param-passing-normal.png
C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines\_config.yml

## Code Structure Guidelines

- **Maximum 300 lines per file**.
- If a file exceeds 300 lines:
  1. Refactor it immediately.
  2. Place the resulting modular, maintainable files in a **folder named after the original file**.
  3. The original file becomes the **index file** that imports the modular refactored files.

- If a file within **nested folders** needs refactoring:
  - Apply the same rules recursively.
  - Keep nesting folders in the same pattern.

**Project Context:**
The project is a modern C++ application. All generated code must strictly follow the C++ Core Guidelines (version available at `C:\Users\Workstation\Desktop\var\c++\docs\CppCoreGuidelines`) and adopt the highest standards of type safety, resource management, performance, maintainability, and security. The project structure includes the following directories for guidance:

- `docs`, `CppCoreGuidelines/docs` → Documentation references and best practices.

- `_includes` → Header files, modularized per logical component.

- `_layouts` → Structural templates for module organization.

- `public` → Public API headers.

- `scripts` → Build, test, or utility scripts.

- `talks` → Design discussions and guidelines presentations.


**Coding Guidelines:**

1. **Modularization and Structure**

  - Use one component per namespace, one header per component where feasible.

  - Each header (`.h`) must have a matching implementation file (`.cpp`) unless the module is header-only by design.

  - Separate interfaces (`public` API) from implementation details (`_includes` and internal subdirectories).

  - Avoid global variables; use scoped objects, `constexpr`, `inline` variables, or `static` members as appropriate.

  - Enforce RAII for all resource management (memory, file handles, threads).

2. **Language Features**

  - Use modern C++17/20/23 features where applicable: `constexpr`, `if consteval`, `concepts`, `span`, `ranges`, `std::unique_ptr`, `std::shared_ptr`, and `std::optional`.

  - Avoid raw pointers except for non-owning references.

  - Prefer strong typing: use `enum class` instead of plain enums, and `struct`/`class` for typed aggregates.

  - Eliminate implicit conversions; mark single-argument constructors `explicit`.

3. **Naming Conventions**

  - CamelCase for types (`MyClass`, `MyStruct`), snake_case for functions and variables (`do_something`, `value_count`).

  - Prefix internal headers with `_` to denote private or implementation-only modules.

  - Use consistent namespace naming aligned with project modules.

4. **Performance**

  - Minimize copies: prefer move semantics and `std::move` where safe.

  - Pass by `const &` for large objects; use `std::span` or `gsl::span` for arrays.

  - Avoid dynamic allocations in performance-critical paths unless justified.

5. **Safety and Security**

  - Strict pointer and memory safety; no dangling pointers, buffer overruns, or undefined behavior.

  - Validate all input, even internal function arguments.

  - Follow guidelines in `SECURITY.md` for potential vulnerabilities.

  - Use exceptions consistently or not at all; never mix with `setjmp/longjmp`.

6. **Documentation and Testing**

  - Each public API must be fully documented, referencing examples in `CppCoreGuidelines/docs`.

  - Unit tests mandatory for all public and complex internal functions.

  - Use automated scripts (`scripts`) for build and testing verification.

7. **Version Control and Collaboration**

  - Follow contributing rules in `CONTRIBUTING.md`.

  - Use code reviews and static analysis to enforce the guidelines.

  - Document architectural decisions and trade-offs in `talks`.

8. **Strictest Mode**

  - Assume the strictest interpretation of Stroustrup’s vision:

    - Zero undefined behavior.

    - Maximum type safety.

    - Complete separation of interface and implementation.

    - Full adherence to RAII, exception safety, and const-correctness.

    - No implicit conversions, no macros except for include guards.

    - Avoid `using namespace` in headers.

9. Version Control and Collaboration

Follow contributing rules in CONTRIBUTING.md.

Use code reviews and static analysis to enforce the guidelines.

Document architectural decisions and trade-offs in talks.

10. Version Control, Commits, and Push Policy

Commit Philosophy:

Commits are atomic, self-contained, and logically complete.

A commit must represent one coherent change — not a mixture of unrelated edits.

Never commit code that does not compile or fails tests.

Commit Frequency:

Commit often, but only when the codebase is in a consistent, stable state.

Avoid large, monolithic commits that bundle unrelated work.

Each functional unit (feature, bug fix, or refactor) should have at least one commit.

Commit Message Format:
Follow a structured, concise format:

<type>: <short summary>

[optional longer description with rationale or references]


Examples:

feat: add memory-safe wrapper for thread management

fix: correct reference leak in resource cleanup

refactor: split Renderer.cpp into RendererCore and RendererUI

test: add unit tests for file serialization

docs: update CONTRIBUTING.md with code style clarifications

Push Policy:

Always commit locally first, run linting, static analysis, and unit tests before pushing.

Push only review-ready changes to shared branches.

Feature branches should be rebased against main or develop before merging to avoid unnecessary merge commits.

Never push directly to protected branches (main, release, stable) without an approved pull request.

Commit and Push Workflow Example:

Make a focused change or feature implementation.

Verify locally (compile, run tests, lint, static analysis).

Stage and review your changes.

Commit with a precise, meaningful message.

Rebase on latest upstream branch.

Push to your remote feature branch.

Open a pull request for review.

Amendment Rules:

Use git commit --amend only to correct minor mistakes in the most recent commit (e.g. typo or missing file).

Use git rebase -i only before pushing to remote; never rewrite public history.

Commit Hygiene:

No temporary or debug code should remain in committed files.

No “WIP”, “temp”, or “fix later” commit messages.

Ensure all commits have proper author information.

Do not commit binary assets or large generated files unless explicitly required.
