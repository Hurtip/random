#include "hurtip/random/random.hpp"

#include <array>
#include <limits>

namespace hurtip::random
{

RandomEngine::RandomEngine()
{
    seed();
}

RandomEngine::RandomEngine(double seedValue)
{
    seed(seedValue);
}

std::int64_t RandomEngine::validateInteger(double value)
{
    if (!std::isfinite(value) ||
        std::trunc(value) != value)
    {
        throw std::invalid_argument(
            "Expected a finite integer."
        );
    }

    if (value < static_cast<double>(minSafeInteger) ||
        value > static_cast<double>(maxSafeInteger))
    {
        throw std::out_of_range(
            "Integer exceeds the supported safe range."
        );
    }

    return static_cast<std::int64_t>(value);
}

std::uint64_t RandomEngine::validateSeed(double value)
{
    const std::int64_t validated = validateInteger(value);

    if (validated < 0)
    {
        throw std::invalid_argument(
            "Seed must be non-negative."
        );
    }

    return static_cast<std::uint64_t>(validated);
}

std::size_t RandomEngine::validateSampleCount(
    double count,
    std::size_t arraySize
)
{
    const std::int64_t validated = validateInteger(count);

    if (validated < 0)
    {
        throw std::invalid_argument(
            "Sample count must be non-negative."
        );
    }

    const auto unsignedCount =
        static_cast<std::uint64_t>(validated);

    if (unsignedCount > arraySize)
    {
        throw std::out_of_range(
            "Sample count exceeds the array size."
        );
    }

    return static_cast<std::size_t>(unsignedCount);
}

double RandomEngine::integer(double min, double max)
{
    const std::int64_t lower = validateInteger(min);
    const std::int64_t upper = validateInteger(max);

    if (lower > upper)
    {
        throw std::invalid_argument(
            "Minimum must not exceed maximum."
        );
    }

    if (lower == upper)
    {
        return min;
    }

    std::uniform_int_distribution<std::int64_t>
        distribution(lower, upper);

    return static_cast<double>(distribution(engine_));
}

double RandomEngine::real()
{
    return real(0.0, 1.0);
}

double RandomEngine::real(double min, double max)
{
    if (!std::isfinite(min) || !std::isfinite(max))
    {
        throw std::invalid_argument(
            "Bounds must be finite numbers."
        );
    }

    if (min > max)
    {
        throw std::invalid_argument(
            "Minimum must not exceed maximum."
        );
    }

    if (min == max)
    {
        return min;
    }

    const double range = max - min;

    if (!std::isfinite(range))
    {
        throw std::out_of_range(
            "Floating-point interval exceeds the supported range."
        );
    }

    std::uniform_real_distribution<double>
        distribution(min, max);

    const double result = distribution(engine_);

    if (result >= max)
    {
        return std::nextafter(max, min);
    }

    return result;
}

bool RandomEngine::boolean()
{
    return boolean(0.5);
}

bool RandomEngine::boolean(double probability)
{
    if (!std::isfinite(probability) ||
        probability < 0.0 ||
        probability > 1.0)
    {
        throw std::invalid_argument(
            "Probability must be between 0 and 1."
        );
    }

    if (probability == 0.0)
    {
        return false;
    }

    if (probability == 1.0)
    {
        return true;
    }

    std::bernoulli_distribution distribution(probability);

    return distribution(engine_);
}

void RandomEngine::seed()
{
    std::random_device device;

    std::array<std::uint32_t, 16> entropy{};

    for (auto& value : entropy)
    {
        value = static_cast<std::uint32_t>(device());
    }

    std::seed_seq sequence(
        entropy.begin(),
        entropy.end()
    );

    engine_.seed(sequence);
}

void RandomEngine::seed(double value)
{
    engine_.seed(validateSeed(value));
}

} // namespace hurtip::random
