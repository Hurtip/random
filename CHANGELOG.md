**English** | [Português (Brasil)](CHANGELOG.pt-BR.md)

# Changelog

Notable changes to Hurtip Random are documented here.

## [Unreleased]

### Added

- Independent C++17 RandomEngine implementation.
- Uniform random integer generation.
- Random floating-point generation.
- Probabilistic boolean generation.
- Random element selection.
- Non-mutating array shuffling.
- Sampling without replacement.
- Deterministic and automatic generator initialization.
- Safe integer range validation.
- Floating-point interval validation.
- Probability and sample count validation.
- Generic array operations using C++ templates.
- CMake build configuration.
- Optional ASan and UBSan support.
- 82 automated test cases.
- GitHub Actions configuration for Linux and Windows.
- English and Brazilian Portuguese documentation.
- Proposed Hurtip usage examples.
- MIT license.

### Validated

- Linux with GCC 14.2.0.
- Debug: 82/82 tests passed.
- Release: 82/82 tests passed.
- ASan and UBSan: 82/82 tests passed.
- Leak detection: no leaks detected.

### Pending

- Remote continuous integration validation.
- Windows compatibility validation.
- Integration with the Hurtip runtime.
