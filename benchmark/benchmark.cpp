#include "search.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>

using namespace std;

// Создаём тестовый набор строк
vector<string> generate_data(size_t size)
{
    vector<string> data;
    data.reserve(size);

    for (size_t i = 0; i < size; ++i)
    {
        if (i % 10 == 0)
        {
            data.push_back("This is a test string with target word");
        }
        else
        {
            data.push_back("This is an ordinary test string");
        }
    }

    return data;
}

// Измеряем время выполнения функции
template <typename Func>
double measure_time(Func func)
{
    vector<double> times;

    for (int i = 0; i < 5; ++i)
    {
        auto start = chrono::steady_clock::now();

        vector<string> result = func();

        auto end = chrono::steady_clock::now();

        chrono::duration<double, milli> elapsed = end - start;
        times.push_back(elapsed.count());
    }

    sort(times.begin(), times.end());

    return times[times.size() / 2];
}

int main()
{
    const string pattern = "target";

    vector<size_t> data_sizes = {
        1000,
        10000,
        100000,
        1000000
    };

    vector<int> thread_counts = {
        1,
        2,
        4,
        8
    };

    filesystem::create_directories("results");

    ofstream file("results/benchmark_results.csv");

    if (!file.is_open())
    {
        cerr << "Error: cannot create CSV file" << endl;
        return 1;
    }

    file << "array_size,threads,time_ms,speedup,matches\n";

    for (size_t size : data_sizes)
    {
        cout << "\nTesting array size: " << size << endl;

        vector<string> data = generate_data(size);

        double sequential_time = measure_time([&]() {
            return find_substring_sequential(data, pattern);
            });

        vector<string> sequential_result =
            find_substring_sequential(data, pattern);

        cout << "Sequential time: " << sequential_time << " ms" << endl;

        for (int threads : thread_counts)
        {
            double elapsed_time;

            vector<string> result;

            if (threads == 1)
            {
                elapsed_time = sequential_time;
                result = sequential_result;
            }
            else
            {
                elapsed_time = measure_time([&]() {
                    return find_substring_parallel(data, pattern, threads);
                    });

                result = find_substring_parallel(data, pattern, threads);
            }

            double speedup = sequential_time / elapsed_time;

            cout << threads << " threads: "
                << elapsed_time << " ms"
                << ", speedup: " << speedup
                << ", matches: " << result.size()
                << endl;

            file << size << ","
                << threads << ","
                << elapsed_time << ","
                << speedup << ","
                << result.size()
                << "\n";
        }
    }

    file.close();

    cout << "\nBenchmark completed!" << endl;
    cout << "Results saved to results/benchmark_results.csv" << endl;

    return 0;
}