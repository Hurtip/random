**English** | [Português (Brasil)](API.pt-BR.md)

# Random Library API

The Random library provides pseudo-random number generation,
probabilistic operations, and random array manipulation.

## Status

Experimental and under development.

The library is implemented independently in C++17.
Integration with the Hurtip runtime will be introduced once
the native library interface is stabilized.

## Usage

```hurtip
Import random
```

The Hurtip examples in this document describe the proposed API
and are not yet executable through the Hurtip runtime.

## Methods

### int(min, max)

Returns a uniformly distributed random integer within the
inclusive interval [min, max].

```hurtip
view(random.int(1, 6))
```

Rules:

- Both arguments must be finite integers.
- The minimum must not exceed the maximum.
- Equal bounds return the specified value.
- Supported bounds: -9007199254740991 to 9007199254740991.

### float()

Returns a uniformly distributed pseudo-random number within
the interval [0, 1).

```hurtip
view(random.float())
```

### float(min, max)

Returns a pseudo-random number within the interval [min, max).

```hurtip
view(random.float(1.5, 10.5))
```

Rules:

- Both arguments must be finite numbers.
- The minimum must not exceed the maximum.
- Equal bounds return the specified value.
- Intervals that cannot be represented safely are rejected.

### bool()

Returns True or False with equal probability.

```hurtip
view(random.bool())
```

### bool(probability)

Returns True with the specified probability.

```hurtip
view(random.bool(0.75))
```

Rules:

- Probability must be a finite number between 0 and 1.
- A probability of 0 always returns False.
- A probability of 1 always returns True.

### choice(array)

Returns a randomly selected element from an array.

```hurtip
Create values = [10, 20, 30]
view(random.choice(values))
```

Rules:

- The array must not be empty.
- Every position has an equal probability of selection.
- The original array is not modified.

### shuffle(array)

Returns a randomly shuffled copy of an array.

```hurtip
Create values = [1, 2, 3, 4, 5]
view(random.shuffle(values))
```

Rules:

- Empty arrays are supported.
- Single-element arrays are supported.
- The original array is not modified.
- Element types and values are preserved.

### sample(array, count)

Returns randomly selected elements without replacement.

```hurtip
Create values = [1, 2, 3, 4, 5]
view(random.sample(values, 3))
```

Rules:

- Count must be a non-negative integer.
- Count must not exceed the array length.
- A count of zero returns an empty array.
- Each array position can be selected at most once.
- Duplicate values may appear if present in the original array.
- The original array is not modified.
- The result is returned in randomized selection order.

### seed(value)

Initializes the pseudo-random generator with a deterministic seed.

```hurtip
random.seed(42)
view(random.int(1, 100))
```

Rules:

- The seed must be a finite, non-negative integer.
- Supported seeds range from 0 to 9007199254740991.
- Identical seeds and operation sequences produce reproducible
  results within the same library implementation and environment.
- Cross-platform reproducibility is not guaranteed.

### seed()

Reinitializes the generator using the available system-provided
randomness source.

```hurtip
random.seed()
```

The Hurtip return semantics of seed operations will be defined
during runtime integration.

## Error Handling

The standalone C++ implementation must reject:

- Invalid numeric arguments.
- Non-finite numbers.
- Unsupported integer ranges.
- Invalid intervals.
- Invalid probabilities.
- Selection from empty arrays.
- Invalid sample sizes.

Runtime-specific argument validation and error translation
will be handled by the future Hurtip integration layer.

## Security

This library uses a pseudo-random number generator.

It must not be used for cryptographic keys, security tokens,
password generation, or other security-sensitive operations.

## Compatibility

- C++17 or later.
- Linux and Windows.
- No external dependencies.
- No direct dependency on the Hurtip runtime.
