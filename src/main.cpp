#include <iostream>
#include <chrono>
#include <string>
#include <vector>

#include "reader.h"
#include "search.h"

using namespace std;

int main()
{
    string filename;
    string pattern;

    cout << "Enter file name: ";
    getline(cin, filename);

    vector<string> data = readFile(filename);

    if (data.empty())
    {
        cout << "File is empty or not found." << endl;
        return 1;
    }

    cout << "Enter substring: ";
    getline(cin, pattern);

    int mode = 1;
    cout << "Select mode (1 - sequential, 2 - parallel): ";
    cin >> mode;

    int num_threads = 1;
    if (mode == 2)
    {
        cout << "Enter number of threads: ";
        cin >> num_threads;
    }

    auto start = chrono::steady_clock::now();

    vector<size_t> result = (mode == 2) ? find_substring_parallel(data, pattern, num_threads) : find_substring_sequential(data, pattern);

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start;

    cout << endl;
    cout << "Elapsed time: " << elapsed.count() << " ms" << endl;
    cout << "Occurrences: " << result.size() << endl;
    cout << "Lines:" << endl;

    for (size_t index : result)
    {
        cout << (index + 1) << endl;
    }

    cout << endl;
    cout << "Matching lines:" << endl;

    for (size_t index : result)
    {
        cout << (index + 1) << ": " << data[index] << endl;
    }
    return 0;
}