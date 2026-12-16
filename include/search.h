#pragma once

#include <string>
#include <vector>
#include <cstddef>

using namespace std;

vector<size_t> find_substring_sequential(
    const vector<string> &lines,
    const string &pattern);

vector<size_t> find_substring_parallel(
    const vector<string> &lines,
    const string &pattern,
    int num_threads);