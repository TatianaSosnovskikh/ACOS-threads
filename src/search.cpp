#include "search.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <thread>
#include <vector>

std::vector<std::string> find_substring_sequential(
    const std::vector<std::string>& lines,
    const std::string& pattern) {
    std::vector<std::string> result;
    result.reserve(lines.size() / 8);

    for (std::size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].find(pattern) != std::string::npos) {
            result.push_back(lines[i]);
        }
    }

    return result;
}

std::vector<std::string> find_substring_parallel(
    const std::vector<std::string>& lines,
    const std::string& pattern,
    int num_threads) {
    if (lines.empty()) {
        return {};
    }

    if (num_threads <= 1) {
        return find_substring_sequential(lines, pattern);
    }

    const std::size_t n = lines.size();
    const std::size_t requested = static_cast<std::size_t>(num_threads);
    const std::size_t threads_count = std::min(requested, n);

    std::vector<std::thread> threads;
    threads.reserve(threads_count);

    std::vector<std::vector<std::string>> local_results(threads_count);

    const std::size_t base = n / threads_count;
    const std::size_t rem = n % threads_count;
    std::size_t begin = 0;

    for (std::size_t t = 0; t < threads_count; ++t) {
        const std::size_t len = base + (t < rem ? 1 : 0);
        const std::size_t end = begin + len;

        threads.emplace_back([&lines, &pattern, &local_results, t, begin, end]() {
            for (std::size_t i = begin; i < end; ++i) {
                if (lines[i].find(pattern) != std::string::npos) {
                    local_results[t].push_back(lines[i]);
                }
            }
        });

        begin = end;
    }

    for (std::thread& th : threads) {
        if (th.joinable()) {
            th.join();
        }
    }

    std::size_t total = 0;
    for (const auto& part : local_results) {
        total += part.size();
    }

    std::vector<std::string> merged;
    merged.reserve(total);
    for (const auto& part : local_results) {
        merged.insert(merged.end(), part.begin(), part.end());
    }

    return merged;
}

std::vector<int> simpleSearch(
    const std::vector<std::string>& data,
    const std::string& pattern) {
    std::vector<int> result;

    for (std::size_t i = 0; i < data.size(); ++i) {
        if (data[i].find(pattern) != std::string::npos) {
            result.push_back(static_cast<int>(i) + 1);
        }
    }

    return result;
}