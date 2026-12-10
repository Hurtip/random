#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace hurtip::random
{

class RandomEngine
{
public:
    static constexpr std::int64_t minSafeInteger =
        -9007199254740991LL;

    static constexpr std::int64_t maxSafeInteger =
        9007199254740991LL;

    RandomEngine();

    explicit RandomEngine(double seedValue);

    double integer(double min, double max);

    double real();

    double real(double min, double max);

    bool boolean();

    bool boolean(double probability);

    void seed();

    void seed(double value);

    template <typename T>
    T choice(const std::vector<T>& values)
    {
        if (values.empty())
        {
            throw std::invalid_argument(
                "Cannot select an element from an empty array."
            );
        }

        std::uniform_int_distribution<std::size_t> distribution(
            0, values.size() - 1
        );

        return values[distribution(engine_)];
    }

    template <typename T>
    std::vector<T> shuffle(const std::vector<T>& values)
    {
        std::vector<T> result = values;

        std::shuffle(
            result.begin(),
            result.end(),
            engine_
        );

        return result;
    }

    template <typename T>
    std::vector<T> sample(
        const std::vector<T>& values,
        double count
    )
    {
        const std::size_t sampleSize =
            validateSampleCount(count, values.size());

        if (sampleSize == 0)
        {
            return {};
        }

        std::vector<std::size_t> indices(values.size());

        for (std::size_t i = 0; i < indices.size(); ++i)
        {
            indices[i] = i;
        }

        std::vector<T> result;
        result.reserve(sampleSize);

        for (std::size_t i = 0; i < sampleSize; ++i)
        {
            std::uniform_int_distribution<std::size_t> distribution(
                i, indices.size() - 1
            );

            const std::size_t selected = distribution(engine_);

            std::swap(indices[i], indices[selected]);

            result.push_back(values[indices[i]]);
        }

        return result;
    }

private:
    std::mt19937_64 engine_;

    static std::int64_t validateInteger(double value);

    static std::uint64_t validateSeed(double value);

    static std::size_t validateSampleCount(
        double count,
        std::size_t arraySize
    );
};

} // namespace hurtip::random
