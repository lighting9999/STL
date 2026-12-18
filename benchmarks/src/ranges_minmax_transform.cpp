// Copyright (c) Microsoft Corporation.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <benchmark/benchmark.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <ranges>
#include <utility>
#include <vector>

struct entry {
    double angle;
    double length;
};

double project(const entry& value) noexcept {
    return std::cos(value.angle) * value.length;
}

std::vector<entry> make_input(const size_t size) {
    std::vector<entry> result;
    result.reserve(size);

    for (size_t i = 0; i < size; ++i) {
        const auto index = static_cast<double>(i);
        result.push_back({index * 0.013, 1.0 + static_cast<double>(i % 97) * 0.01});
    }

    return result;
}

void ranges_min_transform(benchmark::State& state) {
    const auto data = make_input(static_cast<size_t>(state.range(0)));
    const auto view = data | std::views::transform(project);

    for (auto _ : state) {
        benchmark::DoNotOptimize(data.data());
        const auto result = std::ranges::min(view);
        benchmark::DoNotOptimize(result);
    }

    state.SetItemsProcessed(state.iterations() * static_cast<int64_t>(data.size()));
}

void manual_min_transform(benchmark::State& state) {
    const auto data = make_input(static_cast<size_t>(state.range(0)));

    for (auto _ : state) {
        benchmark::DoNotOptimize(data.data());
        auto result = project(data.front());
        for (size_t i = 1; i < data.size(); ++i) {
            result = (std::min)(result, project(data[i]));
        }
        benchmark::DoNotOptimize(result);
    }

    state.SetItemsProcessed(state.iterations() * static_cast<int64_t>(data.size()));
}

void ranges_max_transform(benchmark::State& state) {
    const auto data = make_input(static_cast<size_t>(state.range(0)));
    const auto view = data | std::views::transform(project);

    for (auto _ : state) {
        benchmark::DoNotOptimize(data.data());
        const auto result = std::ranges::max(view);
        benchmark::DoNotOptimize(result);
    }

    state.SetItemsProcessed(state.iterations() * static_cast<int64_t>(data.size()));
}

void manual_max_transform(benchmark::State& state) {
    const auto data = make_input(static_cast<size_t>(state.range(0)));

    for (auto _ : state) {
        benchmark::DoNotOptimize(data.data());
        auto result = project(data.front());
        for (size_t i = 1; i < data.size(); ++i) {
            result = (std::max)(result, project(data[i]));
        }
        benchmark::DoNotOptimize(result);
    }

    state.SetItemsProcessed(state.iterations() * static_cast<int64_t>(data.size()));
}

void ranges_minmax_transform(benchmark::State& state) {
    const auto data = make_input(static_cast<size_t>(state.range(0)));
    const auto view = data | std::views::transform(project);

    for (auto _ : state) {
        benchmark::DoNotOptimize(data.data());
        const auto result = std::ranges::minmax(view);
        benchmark::DoNotOptimize(result);
    }

    state.SetItemsProcessed(state.iterations() * static_cast<int64_t>(data.size()));
}

void manual_minmax_transform(benchmark::State& state) {
    const auto data = make_input(static_cast<size_t>(state.range(0)));

    for (auto _ : state) {
        benchmark::DoNotOptimize(data.data());
        auto min_value = project(data.front());
        auto max_value = min_value;

        for (size_t i = 1; i < data.size(); ++i) {
            const auto value = project(data[i]);
            min_value       = (std::min)(min_value, value);
            max_value       = (std::max)(max_value, value);
        }

        benchmark::DoNotOptimize(min_value);
        benchmark::DoNotOptimize(max_value);
    }

    state.SetItemsProcessed(state.iterations() * static_cast<int64_t>(data.size()));
}

BENCHMARK(ranges_min_transform)->RangeMultiplier(8)->Range(8, 1 << 17);
BENCHMARK(manual_min_transform)->RangeMultiplier(8)->Range(8, 1 << 17);
BENCHMARK(ranges_max_transform)->RangeMultiplier(8)->Range(8, 1 << 17);
BENCHMARK(manual_max_transform)->RangeMultiplier(8)->Range(8, 1 << 17);
BENCHMARK(ranges_minmax_transform)->RangeMultiplier(8)->Range(8, 1 << 17);
BENCHMARK(manual_minmax_transform)->RangeMultiplier(8)->Range(8, 1 << 17);

BENCHMARK_MAIN();
