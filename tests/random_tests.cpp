#include "hurtip/random/random.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

using hurtip::random::RandomEngine;

namespace
{

std::size_t passed = 0;
std::size_t failed = 0;

constexpr double safeMax = 9007199254740991.0;
constexpr double safeMin = -9007199254740991.0;

const double nanValue =
    std::numeric_limits<double>::quiet_NaN();

const double infinity =
    std::numeric_limits<double>::infinity();

void require(bool condition)
{
    if (!condition)
    {
        throw std::runtime_error("Condition failed.");
    }
}

template <typename Function>
void test(const std::string& name, Function function)
{
    try
    {
        function();

        ++passed;

        std::cout << "[PASS] " << name << '\n';
    }
    catch (const std::exception& error)
    {
        ++failed;

        std::cerr << "[FAIL] " << name
                  << ": " << error.what() << '\n';
    }
    catch (...)
    {
        ++failed;

        std::cerr << "[FAIL] " << name
                  << ": Unknown exception\n";
    }
}

template <typename Exception, typename Function>
void expectException(Function function)
{
    try
    {
        function();
    }
    catch (const Exception&)
    {
        return;
    }

    throw std::runtime_error(
        "Expected exception was not thrown."
    );
}

void testInteger()
{
    RandomEngine engine(42);

    test("integer: positive interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value = engine.integer(1, 10);

            require(value >= 1 && value <= 10);
            require(std::trunc(value) == value);
        }
    });

    test("integer: negative interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value = engine.integer(-100, -1);

            require(value >= -100 && value <= -1);
        }
    });

    test("integer: mixed interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value = engine.integer(-10, 10);

            require(value >= -10 && value <= 10);
        }
    });

    test("integer: equal bounds", [&]
    {
        require(engine.integer(5, 5) == 5);
    });

    test("integer: zero bounds", [&]
    {
        require(engine.integer(0, 0) == 0);
    });

    test("integer: safe minimum", [&]
    {
        require(engine.integer(safeMin, safeMin) == safeMin);
    });

    test("integer: safe maximum", [&]
    {
        require(engine.integer(safeMax, safeMax) == safeMax);
    });

    test("integer: full safe interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value =
                engine.integer(safeMin, safeMax);

            require(value >= safeMin && value <= safeMax);
            require(std::trunc(value) == value);
        }
    });

    test("integer: reversed bounds", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.integer(10, 1);
        });
    });

    test("integer: fractional minimum", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.integer(1.5, 10);
        });
    });

    test("integer: fractional maximum", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.integer(1, 10.5);
        });
    });

    test("integer: NaN", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.integer(nanValue, 10);
        });
    });

    test("integer: infinity", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.integer(1, infinity);
        });
    });

    test("integer: above safe maximum", [&]
    {
        expectException<std::out_of_range>([&]
        {
            engine.integer(0, safeMax + 1);
        });
    });

    test("integer: below safe minimum", [&]
    {
        expectException<std::out_of_range>([&]
        {
            engine.integer(safeMin - 1, 0);
        });
    });
}

void testReal()
{
    RandomEngine engine(42);

    test("real: default interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value = engine.real();

            require(value >= 0.0 && value < 1.0);
        }
    });

    test("real: positive interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value = engine.real(1.5, 10.5);

            require(value >= 1.5 && value < 10.5);
        }
    });

    test("real: negative interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value = engine.real(-10.5, -1.5);

            require(value >= -10.5 && value < -1.5);
        }
    });

    test("real: mixed interval", [&]
    {
        for (int i = 0; i < 1000; ++i)
        {
            const double value = engine.real(-10.0, 10.0);

            require(value >= -10.0 && value < 10.0);
        }
    });

    test("real: equal bounds", [&]
    {
        require(engine.real(2.5, 2.5) == 2.5);
    });

    test("real: adjacent floating-point bounds", [&]
    {
        const double lower = 1.0;
        const double upper = std::nextafter(lower, 2.0);

        for (int i = 0; i < 1000; ++i)
        {
            require(engine.real(lower, upper) == lower);
        }
    });

    test("real: reversed bounds", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.real(10, 1);
        });
    });

    test("real: NaN", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.real(nanValue, 1);
        });
    });

    test("real: positive infinity", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.real(0, infinity);
        });
    });

    test("real: negative infinity", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.real(-infinity, 0);
        });
    });

    test("real: interval overflow", [&]
    {
        const double maximum =
            std::numeric_limits<double>::max();

        expectException<std::out_of_range>([&]
        {
            engine.real(-maximum, maximum);
        });
    });
}

void testBoolean()
{
    RandomEngine engine(42);

    test("boolean: default probability", [&]
    {
        bool foundTrue = false;
        bool foundFalse = false;

        for (int i = 0; i < 1000; ++i)
        {
            if (engine.boolean())
            {
                foundTrue = true;
            }
            else
            {
                foundFalse = true;
            }
        }

        require(foundTrue && foundFalse);
    });

    test("boolean: zero probability", [&]
    {
        for (int i = 0; i < 100; ++i)
        {
            require(!engine.boolean(0));
        }
    });

    test("boolean: full probability", [&]
    {
        for (int i = 0; i < 100; ++i)
        {
            require(engine.boolean(1));
        }
    });

    test("boolean: negative probability", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.boolean(-0.1);
        });
    });

    test("boolean: probability above one", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.boolean(1.1);
        });
    });

    test("boolean: NaN probability", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.boolean(nanValue);
        });
    });

    test("boolean: infinite probability", [&]
    {
        expectException<std::invalid_argument>([&]
        {
            engine.boolean(infinity);
        });
    });
}

void testChoice()
{
    RandomEngine engine(42);

    test("choice: numeric array", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        for (int i = 0; i < 1000; ++i)
        {
            const int result = engine.choice(values);

            require(
                std::find(values.begin(), values.end(), result)
                != values.end()
            );
        }
    });

    test("choice: string array", [&]
    {
        const std::vector<std::string> values = {"a", "b"};

        const auto result = engine.choice(values);

        require(result == "a" || result == "b");
    });

    test("choice: boolean array", [&]
    {
        const std::vector<bool> values = {true};

        require(engine.choice(values));
    });

    test("choice: single element", [&]
    {
        const std::vector<int> values = {42};

        require(engine.choice(values) == 42);
    });

    test("choice: empty array", [&]
    {
        const std::vector<int> values;

        expectException<std::invalid_argument>([&]
        {
            engine.choice(values);
        });
    });

    test("choice: original array preserved", [&]
    {
        const std::vector<int> values = {1, 2, 3};
        const auto original = values;

        engine.choice(values);

        require(values == original);
    });
}

void testShuffle()
{
    RandomEngine engine(42);

    test("shuffle: preserves all elements", [&]
    {
        const std::vector<int> values = {1, 2, 3, 4, 5};

        auto result = engine.shuffle(values);

        std::sort(result.begin(), result.end());

        require(result == values);
    });

    test("shuffle: preserves original array", [&]
    {
        const std::vector<int> values = {1, 2, 3};
        const auto original = values;

        engine.shuffle(values);

        require(values == original);
    });

    test("shuffle: empty array", [&]
    {
        const std::vector<int> values;

        require(engine.shuffle(values).empty());
    });

    test("shuffle: single element", [&]
    {
        const std::vector<int> values = {42};

        require(engine.shuffle(values) == values);
    });

    test("shuffle: duplicate elements", [&]
    {
        const std::vector<int> values = {1, 1, 2, 2, 3};

        auto result = engine.shuffle(values);

        std::sort(result.begin(), result.end());

        require(result == values);
    });

    test("shuffle: boolean array", [&]
    {
        const std::vector<bool> values = {true, false, true};

        const auto result = engine.shuffle(values);

        require(result.size() == values.size());
        require(std::count(result.begin(), result.end(), true) == 2);
    });
}

void testSample()
{
    RandomEngine engine(42);

    test("sample: requested size", [&]
    {
        const std::vector<int> values = {1, 2, 3, 4, 5};

        require(engine.sample(values, 3).size() == 3);
    });

    test("sample: without replacement", [&]
    {
        const std::vector<int> values = {1, 2, 3, 4, 5};

        for (int i = 0; i < 100; ++i)
        {
            const auto result = engine.sample(values, 4);

            const std::set<int> unique(
                result.begin(), result.end()
            );

            require(unique.size() == result.size());

            for (const auto value : result)
            {
                require(
                    std::find(values.begin(), values.end(), value)
                    != values.end()
                );
            }
        }
    });

    test("sample: zero count", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        require(engine.sample(values, 0).empty());
    });

    test("sample: empty array with zero count", [&]
    {
        const std::vector<int> values;

        require(engine.sample(values, 0).empty());
    });

    test("sample: empty array with positive count", [&]
    {
        const std::vector<int> values;

        expectException<std::out_of_range>([&]
        {
            engine.sample(values, 1);
        });
    });

    test("sample: full array", [&]
    {
        const std::vector<int> values = {1, 2, 3, 4};

        auto result = engine.sample(values, 4);

        std::sort(result.begin(), result.end());

        require(result == values);
    });

    test("sample: negative count", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        expectException<std::invalid_argument>([&]
        {
            engine.sample(values, -1);
        });
    });

    test("sample: fractional count", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        expectException<std::invalid_argument>([&]
        {
            engine.sample(values, 1.5);
        });
    });

    test("sample: excessive count", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        expectException<std::out_of_range>([&]
        {
            engine.sample(values, 4);
        });
    });

    test("sample: NaN count", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        expectException<std::invalid_argument>([&]
        {
            engine.sample(values, nanValue);
        });
    });

    test("sample: infinite count", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        expectException<std::invalid_argument>([&]
        {
            engine.sample(values, infinity);
        });
    });

    test("sample: count above safe maximum", [&]
    {
        const std::vector<int> values = {1, 2, 3};

        expectException<std::out_of_range>([&]
        {
            engine.sample(values, safeMax + 1);
        });
    });

    test("sample: duplicate values", [&]
    {
        const std::vector<int> values = {1, 1, 1};

        const auto result = engine.sample(values, 2);

        require(result == std::vector<int>({1, 1}));
    });

    test("sample: original array preserved", [&]
    {
        const std::vector<int> values = {1, 2, 3};
        const auto original = values;

        engine.sample(values, 2);

        require(values == original);
    });
}

void testGenericTypes()
{
    RandomEngine engine(42);

    using Value = std::variant<double, std::string, bool>;

    const std::vector<Value> values = {
        10.0,
        std::string("Hurtip"),
        true
    };

    test("generic: mixed value choice", [&]
    {
        const auto result = engine.choice(values);

        require(
            std::find(values.begin(), values.end(), result)
            != values.end()
        );
    });

    test("generic: mixed value shuffle", [&]
    {
        auto result = engine.shuffle(values);
        auto original = values;

        std::sort(result.begin(), result.end());
        std::sort(original.begin(), original.end());

        require(result == original);
    });

    test("generic: mixed value sample", [&]
    {
        const auto result = engine.sample(values, 2);

        require(result.size() == 2);
        require(result[0] != result[1]);

        for (const auto& value : result)
        {
            require(
                std::find(values.begin(), values.end(), value)
                != values.end()
            );
        }
    });

    test("generic: nested arrays", [&]
    {
        const std::vector<std::vector<int>> nested = {
            {1, 2},
            {3, 4}
        };

        auto result = engine.sample(nested, 2);

        std::sort(result.begin(), result.end());

        require(result == nested);
    });
}

void testSeed()
{
    test("seed: deterministic integer sequence", []
    {
        RandomEngine first(42);
        RandomEngine second(42);

        for (int i = 0; i < 1000; ++i)
        {
            require(
                first.integer(1, 100)
                == second.integer(1, 100)
            );
        }
    });

    test("seed: deterministic mixed operations", []
    {
        RandomEngine first(42);
        RandomEngine second(42);

        const std::vector<int> values = {1, 2, 3, 4};

        for (int i = 0; i < 100; ++i)
        {
            require(first.real() == second.real());
            require(first.boolean() == second.boolean());
            require(first.choice(values) == second.choice(values));
            require(first.shuffle(values) == second.shuffle(values));
            require(first.sample(values, 2) == second.sample(values, 2));
        }
    });

    test("seed: reseeding restores sequence", []
    {
        RandomEngine engine(42);

        const double first = engine.real();

        engine.real();
        engine.seed(42);

        require(engine.real() == first);
    });

    test("seed: independent instances", []
    {
        RandomEngine first(42);
        RandomEngine second(42);
        RandomEngine reference(42);

        first.real();
        first.real();

        require(second.real() == reference.real());
    });

    test("seed: zero seed", []
    {
        RandomEngine first(0);
        RandomEngine second(0);

        require(first.real() == second.real());
    });

    test("seed: maximum safe seed", []
    {
        RandomEngine first(safeMax);
        RandomEngine second(safeMax);

        require(first.real() == second.real());
    });

    test("seed: negative seed", []
    {
        expectException<std::invalid_argument>([]
        {
            RandomEngine engine(-1);
        });
    });

    test("seed: fractional seed", []
    {
        expectException<std::invalid_argument>([]
        {
            RandomEngine engine(1.5);
        });
    });

    test("seed: NaN seed", []
    {
        expectException<std::invalid_argument>([]
        {
            RandomEngine engine(nanValue);
        });
    });

    test("seed: infinite seed", []
    {
        expectException<std::invalid_argument>([]
        {
            RandomEngine engine(infinity);
        });
    });

    test("seed: unsupported seed", []
    {
        expectException<std::out_of_range>([]
        {
            RandomEngine engine(safeMax + 1);
        });
    });

    test("seed: automatic initialization", []
    {
        RandomEngine engine;

        const double value = engine.real();

        require(value >= 0 && value < 1);
    });

    test("seed: automatic reseeding", []
    {
        RandomEngine engine(42);

        engine.seed();

        const double value = engine.real();

        require(value >= 0 && value < 1);
    });
}

void testRecovery()
{
    test("recovery: invalid arguments preserve generator state", []
    {
        RandomEngine engine(42);
        RandomEngine reference(42);

        expectException<std::invalid_argument>([&]
        {
            engine.integer(10, 1);
        });

        expectException<std::invalid_argument>([&]
        {
            engine.boolean(-1);
        });

        expectException<std::invalid_argument>([&]
        {
            engine.real(nanValue, 1);
        });

        expectException<std::invalid_argument>([&]
        {
            engine.seed(-1);
        });

        require(engine.real() == reference.real());
    });

    test("recovery: invalid array operations preserve state", []
    {
        RandomEngine engine(42);
        RandomEngine reference(42);

        const std::vector<int> values;

        expectException<std::invalid_argument>([&]
        {
            engine.choice(values);
        });

        expectException<std::out_of_range>([&]
        {
            engine.sample(values, 1);
        });

        require(engine.real() == reference.real());
    });

    test("state: deterministic operations preserve state", []
    {
        RandomEngine engine(42);
        RandomEngine reference(42);

        engine.integer(5, 5);
        engine.real(2.5, 2.5);
        engine.boolean(0);
        engine.boolean(1);

        require(engine.real() == reference.real());
    });
}

void testStatistics()
{
    test("statistics: integer distribution", []
    {
        RandomEngine engine(42);

        std::array<int, 6> frequencies{};

        constexpr int iterations = 60000;

        for (int i = 0; i < iterations; ++i)
        {
            const auto index = static_cast<std::size_t>(
                engine.integer(1, 6) - 1
            );

            require(index < frequencies.size());

            ++frequencies[index];
        }

        for (const int frequency : frequencies)
        {
            require(frequency >= 9500);
            require(frequency <= 10500);
        }
    });

    test("statistics: real distribution mean", []
    {
        RandomEngine engine(42);

        constexpr int iterations = 50000;

        double sum = 0.0;

        for (int i = 0; i < iterations; ++i)
        {
            sum += engine.real();
        }

        const double mean = sum / iterations;

        require(std::abs(mean - 0.5) < 0.02);
    });

    test("statistics: boolean probability", []
    {
        RandomEngine engine(42);

        constexpr int iterations = 50000;

        int successes = 0;

        for (int i = 0; i < iterations; ++i)
        {
            if (engine.boolean(0.75))
            {
                ++successes;
            }
        }

        const double ratio =
            static_cast<double>(successes) / iterations;

        require(std::abs(ratio - 0.75) < 0.02);
    });
}

} // namespace

int main()
{
    std::cout << "Hurtip Random Test Suite\n\n";

    testInteger();
    testReal();
    testBoolean();
    testChoice();
    testShuffle();
    testSample();
    testGenericTypes();
    testSeed();
    testRecovery();
    testStatistics();

    std::cout << "\n==============================\n";
    std::cout << "Total:  " << passed + failed << '\n';
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "==============================\n";

    return failed == 0 ? 0 : 1;
}
