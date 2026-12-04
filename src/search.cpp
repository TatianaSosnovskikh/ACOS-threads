#include "search.h"

#include <algorithm>
#include <cstddef>
#include <thread>

using namespace std;

vector<string> find_substring_sequential(
    const vector<string>& lines,
    const string& pattern) 
{
    vector<string> result;

    vector<int> indices = simpleSearch(lines, pattern);
    result.reserve(indices.size());

    for (int index : indices)
    {
        result.push_back(lines[index - 1]);
    }

    return result;
}

vector<string> find_substring_parallel(
    const vector<string>& lines,
    const string& pattern,
    int num_threads) 
{
    if (lines.empty()) {
        return {};
    }

    if (num_threads <= 1) {
        return find_substring_sequential(lines, pattern);
    }

    const size_t n = lines.size();
    const size_t requested = static_cast<size_t>(num_threads);
    const size_t threads_count = min(requested, n);

    vector<thread> threads;
    threads.reserve(threads_count);

    vector<vector<string>> local_results(threads_count);

    const size_t base = n / threads_count;
    const size_t rem = n % threads_count;
    size_t begin = 0;

    for (size_t t = 0; t < threads_count; ++t) {
        const size_t len = base + (t < rem ? 1 : 0);
        const size_t end = begin + len;

        threads.emplace_back([&lines, &pattern, &local_results, t, begin, end]() {
            for (size_t i = begin; i < end; ++i) {
                if (lines[i].find(pattern) != string::npos) {
                    local_results[t].push_back(lines[i]);
                }
            }
        });

        begin = end;
    }

    for (thread& th : threads) {
        if (th.joinable()) {
            th.join();
        }
    }

    size_t total = 0;
    for (const auto& part : local_results) {
        total += part.size();
    }

    vector<string> merged;
    merged.reserve(total);

    for (const auto& part : local_results) {
        merged.insert(merged.end(), part.begin(), part.end());
    }

    return merged;
}

vector<int> simpleSearch(
    const vector<string>& data,
    const string& pattern) 
{
    vector<int> result;

    for (size_t i = 0; i < data.size(); ++i) {
        if (data[i].find(pattern) != string::npos) {
            result.push_back(static_cast<int>(i) + 1);
        }
    }

    return result;
}