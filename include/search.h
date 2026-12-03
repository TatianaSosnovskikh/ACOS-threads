#pragma once

#include <string>
#include <vector>

std::vector<std::string> find_substring_sequential(
    const std::vector<std::string>& lines,
    const std::string& pattern);

std::vector<std::string> find_substring_parallel(
    const std::vector<std::string>& lines,
    const std::string& pattern,
    int num_threads);

std::vector<int> simpleSearch(
    const std::vector<std::string>& data,
    const std::string& pattern);