**English** | [Português (Brasil)](README.pt-BR.md)

# Hurtip Random

An experimental, independent pseudo-random library for Hurtip.

Random provides numerical generation, probabilistic operations,
random selection, shuffling, and sampling without replacement.

Developed in C++17 with no external dependencies.

## Status

The standalone C++ implementation is functional.

Integration with the Hurtip runtime is pending stabilization
of the native library interface.

## Features

| Method | Description |
| --- | --- |
| int | Random integer generation |
| float | Random floating-point generation |
| bool | Probabilistic boolean generation |
| choice | Random element selection |
| shuffle | Randomized array copy |
| sample | Sampling without replacement |
| seed | Generator initialization and reproducibility |

## Proposed Hurtip usage

```hurtip
Import random

view(random.int(1, 6))
view(random.float())
view(random.bool(0.75))

Create values = [10, 20, 30, 40]

view(random.choice(values))
view(random.shuffle(values))
view(random.sample(values, 2))
```

These examples describe the proposed Hurtip API and are not
yet executable through the Hurtip runtime.

## Requirements

- C++17 compatible compiler.
- CMake 3.16 or later.
- No external dependencies.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

## Tests

```bash
ctest --test-dir build -C Debug --output-on-failure
```

The initial implementation contains 82 automated test cases.

Local validation on Linux with GCC 14.2.0:

- Debug: 82/82 passed.
- Release: 82/82 passed.
- ASan and UBSan: 82/82 passed.
- Leak detection: no leaks detected.

Windows validation is pending continuous integration results.

## Documentation

- [API reference](docs/API.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Contributing](CONTRIBUTING.md)
- [Security](SECURITY.md)
- [Changelog](CHANGELOG.md)

## Security

Random is not a cryptographically secure library.

Do not use it for passwords, security tokens, cryptographic keys,
or other security-sensitive operations.

## Hurtip

Main project: https://github.com/hurtip/hurtip

## License

MIT. See [LICENSE](LICENSE).
