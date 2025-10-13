---
mode: agent
---
```yaml
## Task Definition: Full Compliance with C++ Core Guidelines

**Objective:**  Develop and maintain a modern C++ application that fully adheres to the highest standards outlined in the provided documentation directories, including strict modularization, type safety, performance, security, and maintainability.
```

### **Requirements**

1. **Project Structure & Modularity**

  - Follow the `_includes` and `_layouts` directories for header and module organization.

  - Maintain strict separation between public API (`public`) and internal implementations (`_includes`).

  - Use namespaces consistently and avoid global variables.

  - Each header file (`.h`) must have a matching implementation file (`.cpp`) unless explicitly header-only.

2. **Coding Standards**

  - Enforce all rules in `CppCoreGuidelines.md`, `C++ Core Guidelines.md`, and related documentation.

  - Apply RAII for all resource management.

  - Use modern C++17/20/23 features (e.g., `constexpr`, `concepts`, `std::unique_ptr`, `std::optional`).

  - Avoid raw pointers except for non-owning references.

  - No implicit conversions; single-argument constructors must be `explicit`.

  - Strict type safety, const-correctness, and exception safety.

3. **Performance**

  - Minimize copies and unnecessary allocations.

  - Pass large objects by `const &` or `std::span`.

  - Avoid dynamic allocations in performance-critical paths unless justified.

4. **Safety & Security**

  - Follow `SECURITY.md` guidelines.

  - Validate all inputs.

  - Eliminate dangling pointers, buffer overflows, and undefined behavior.

  - Consistent exception handling; do not mix with `setjmp/longjmp`.

5. **Documentation**

  - All public APIs must be documented using `docs` and examples from `CppCoreGuidelines/docs`.

  - Include architectural decisions in `talks`.

  - Maintain code-level documentation referencing `README.md` and `CppCoreGuidelines.md`.

6. **Testing & Automation**

  - Unit tests mandatory for all public and complex internal functions.

  - Use scripts in `scripts` for build automation, testing, and CI/CD (including `.travis.yml`).

7. **Collaboration**

  - Follow `CONTRIBUTING.md` for code reviews and pull requests.

  - Use static analysis to enforce guideline compliance.


---

### **Constraints**

- Avoid `using namespace` in headers.

- No macros except for include guards.

- Maximum separation of interface and implementation.

- Full adherence to the strictest interpretation of Stroustrup’s vision of safe, maintainable C++.


---

### **Success Criteria**

0. **Limit files to 300 lines.**

- **Exceeding 300 lines? Refactor immediately:**
  - Split the code into smaller, maintainable modules.
  - Place these modules in a **folder named after the original file**.
  - Keep the original file as an **index** to import the modules.

- **Nested folders follow the same pattern:**
  - If a file inside a nested folder grows too large, refactor it.
  - Create a subfolder with the same name and use the original file as an index.
  - Repeat recursively as needed.

- This ensures **modularity, clarity, and predictable structure** throughout the project.

1. Code passes static analysis tools and all automated tests.

2. No undefined behavior, memory leaks, or security vulnerabilities.

3. Full modular separation with all public APIs documented.

4. Consistent use of modern C++ language features per guidelines.

5. All build scripts, CI/CD configurations, and automated tests are functional and reproducible.

# Environment Information and PowerShell Usage for Claude

- **Operating System:** Windows 11
- **Standard Terminal:** Command Prompt (Command Prompt for Developers)
- **Notes:**
  - All terminal commands should assume `cmd.exe` syntax.
  - PowerShell commands can be executed from `cmd.exe` using the following patterns:
    1. **Inline PowerShell command:**
       ```cmd
       powershell -Command "Write-Output 'Hello from PowerShell'"
       ```
    2. **Interactive PowerShell session:**
       ```cmd
       powershell
       ```
       (type `exit` to return to `cmd`)
    3. **Run a PowerShell script file:**
       ```cmd
       powershell -File "C:\Path\To\script.ps1"
       ```
    4. **Handling quotes in inline commands:**
       ```cmd
       powershell -Command "Write-Host \"Hello from PowerShell in CMD\""
       ```
  - File paths should use Windows-style backslashes (`C:\Path\To\File`).
  - Any environment variable changes should assume typical Windows 11 behavior.
  - Only suggest PowerShell commands if explicitly requested, otherwise use `cmd.exe` commands.
