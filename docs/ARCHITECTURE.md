**English** | [Português (Brasil)](ARCHITECTURE.pt-BR.md)

# Random Library Architecture

## Design goals

- Independence from the Hurtip runtime.
- No external dependencies.
- Explicit generator state ownership.
- Predictable argument validation.
- Reproducible seeded operations.
- Generic array manipulation.
- Compatibility with C++17.

## Project structure

| Path | Responsibility |
| --- | --- |
| include/hurtip/random/random.hpp | Public interface and templates |
| src/random.cpp | Numerical operations and validation |
| tests/random_tests.cpp | Automated test suite |
| CMakeLists.txt | Build configuration |
| .github/workflows/ci.yml | Continuous integration |

## RandomEngine

RandomEngine owns an instance of std::mt19937_64.

Each instance maintains its own generator state.
No shared global generator is required.

## Numerical operations

Integer operations use std::uniform_int_distribution.

Floating-point operations use std::uniform_real_distribution.
The upper bound is excluded for non-degenerate intervals.

Boolean operations use std::bernoulli_distribution.

Integer arguments are restricted to the safe integer range
of the double representation.

## Array operations

Array operations use C++ templates and std::vector.

- choice selects a uniformly distributed array position.
- shuffle uses std::shuffle on a copy.
- sample uses partial Fisher-Yates selection over array indices.

The original array is not modified.

Sampling requires auxiliary memory proportional to the
original array length.

## Generator initialization

Explicit seeds initialize deterministic sequences.

Automatic initialization uses std::random_device
and std::seed_seq.

Reproducibility is supported within the same implementation
and environment, but is not guaranteed across platforms.

## Validation and error handling

Invalid arguments are rejected using standard C++ exceptions.

The implementation uses std::invalid_argument and
std::out_of_range for argument validation.

Rejected arguments do not advance the generator state.

Equal numerical bounds and boolean probabilities of zero
or one do not advance the generator state.

## Thread safety

Concurrent access to the same RandomEngine instance
requires external synchronization.

Independent instances do not share generator state.

## Runtime integration

The future integration layer will handle:

- Hurtip argument conversion.
- Native method registration.
- Runtime value conversion.
- Exception translation.
- Generator lifetime management.

The standalone library must remain independent
of Hurtip runtime headers and internal types.

## Security limitations

The generator is not cryptographically secure.
