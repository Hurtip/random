**English** | [Português (Brasil)](CONTRIBUTING.pt-BR.md)

# Contributing to Hurtip Random

Contributions, experiments, bug reports, and suggestions are welcome.

You do not need to be an experienced C++ developer to contribute.

## Getting started

1. Fork the repository.
2. Clone your fork.
3. Create a dedicated branch.
4. Implement and test your changes.
5. Open a pull request describing your contribution.

## Development requirements

- C++17 or later.
- CMake 3.16 or later.
- No external dependencies.

## Branch conventions

- feature/ for new functionality.
- fix/ for bug fixes.
- docs/ for documentation.
- test/ for test improvements.
- refactor/ for internal restructuring.

## Development guidelines

- Preserve independence from the Hurtip runtime.
- Avoid unnecessary external dependencies.
- Preserve existing documented behavior.
- Validate numerical arguments before processing.
- Add tests for new functionality and bug fixes.
- Keep code, comments, and commit messages in English.
- Keep English and Brazilian Portuguese documentation synchronized.

## Local validation

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

On supported Linux configurations, also validate with sanitizers.

```bash
cmake -S . -B build-sanitizers \
    -DCMAKE_BUILD_TYPE=Debug \
    -DHURTIP_RANDOM_ENABLE_SANITIZERS=ON

cmake --build build-sanitizers

ctest --test-dir build-sanitizers --output-on-failure
```

## Pull requests

Describe:

- What changed.
- Why the change is necessary.
- Which tests were added or executed.
- Whether documented behavior was affected.

Changes should be reviewed before merging.

## Artificial intelligence

AI-assisted contributions are welcome.

Contributors are responsible for understanding, reviewing,
and validating the code they submit.

## License

Contributions are accepted under the project's MIT license.
