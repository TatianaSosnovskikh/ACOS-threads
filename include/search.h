#pragma once

#include <string>
#include <vector>

using namespace std;

vector<string> find_substring_sequential(
    const vector<string>& lines,
    const string& pattern);

vector<string> find_substring_parallel(
    const vector<string>& lines,
    const string& pattern,
    int num_threads);

vector<int> simpleSearch(
    const vector<string>& data,
    const string& pattern);