#include "search.h"

#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

void test_existing_substring() {
    const std::vector<std::string> lines = {
        "alpha beta",
        "kernel thread scheduler",
        "memory paging"
    };
    const std::vector<std::string> expected = {"kernel thread scheduler"};
    const auto res = find_substring_parallel(lines, "thread", 2);
    assert(res == expected);
}

void test_missing_substring() {
    const std::vector<std::string> lines = {
        "first line",
        "second line",
        "third line"
    };
    const auto res = find_substring_parallel(lines, "mutex", 4);
    assert(res.empty());
}

void test_multiple_matches() {
    const std::vector<std::string> lines = {
        "error: disk timeout",
        "info: ok",
        "error: network drop",
        "warn: high load",
        "error: permission denied"
    };
    const std::vector<std::string> expected = {
        "error: disk timeout",
        "error: network drop",
        "error: permission denied"
    };
    const auto res = find_substring_parallel(lines, "error", 2);
    assert(res == expected);
}

void test_empty_array() {
    const std::vector<std::string> lines = {};
    const auto seq = find_substring_sequential(lines, "abc");
    const auto par = find_substring_parallel(lines, "abc", 4);
    assert(seq.empty());
    assert(par.empty());
}

void test_empty_pattern() {
    const std::vector<std::string> lines = {
        "one",
        "",
        "three",
        "four"
    };
    const std::vector<std::string> expected = {"one", "", "three", "four"};
    const auto res = find_substring_parallel(lines, "", 2);
    assert(res == expected);
}

void test_single_element() {
    const std::vector<std::string> match_vec = {"single target line"};
    const std::vector<std::string> expected_match = {"single target line"};
    const auto res_match = find_substring_parallel(match_vec, "target", 4);
    assert(res_match == expected_match);

    const std::vector<std::string> no_match_vec = {"single other line"};
    const auto res_no_match = find_substring_parallel(no_match_vec, "target", 4);
    assert(res_no_match.empty());
}

void test_one_thread_matches_sequential() {
    std::vector<std::string> lines;
    lines.reserve(200);
    for (std::size_t i = 0; i < 200; ++i) {
        lines.push_back((i % 7 == 0) ? "item_match_node" : "item_plain_node");
    }

    const auto seq = find_substring_sequential(lines, "match");
    const auto par_1 = find_substring_parallel(lines, "match", 1);
    assert(par_1 == seq);
}

void test_multiple_threads_match_sequential() {
    std::vector<std::string> lines;
    lines.reserve(5000);
    for (std::size_t i = 0; i < 5000; ++i) {
        if (i % 13 == 0) {
            lines.push_back("log_entry_CRITICAL_state");
        } else if (i % 29 == 0) {
            lines.push_back("log_entry_WARN_state");
        } else {
            lines.push_back("log_entry_INFO_state");
        }
    }

    const auto seq = find_substring_sequential(lines, "CRITICAL");
    for (int threads : {2, 4, 8}) {
        const auto par = find_substring_parallel(lines, "CRITICAL", threads);
        assert(par == seq);
    }
}

void test_more_threads_than_lines() {
    const std::vector<std::string> lines = {
        "line_zero_hit",
        "line_one_miss",
        "line_two_hit"
    };
    const std::vector<std::string> expected = {"line_zero_hit", "line_two_hit"};
    const auto res = find_substring_parallel(lines, "hit", 16);
    assert(res == expected);
}

void test_duplicate_lines() {
    const std::vector<std::string> lines = {
        "dup_pattern_line",
        "dup_pattern_line",
        "other_line",
        "dup_pattern_line",
        "dup_pattern_line"
    };
    const std::vector<std::string> expected = {
        "dup_pattern_line",
        "dup_pattern_line",
        "dup_pattern_line",
        "dup_pattern_line"
    };
    const auto res = find_substring_parallel(lines, "dup_pattern", 3);
    assert(res == expected);
}

void test_simple_search_compatibility() {
    const std::vector<std::string> lines = {
        "alpha",
        "beta match",
        "gamma",
        "delta match"
    };
    const auto par = find_substring_parallel(lines, "match", 2);
    const auto simple = simpleSearch(lines, "match");
    assert(simple.size() == par.size());
    assert(simple.size() == 2);
}

int main() {
    test_existing_substring();
    test_missing_substring();
    test_multiple_matches();
    test_empty_array();
    test_empty_pattern();
    test_single_element();
    test_one_thread_matches_sequential();
    test_multiple_threads_match_sequential();
    test_more_threads_than_lines();
    test_duplicate_lines();
    test_simple_search_compatibility();

    std::cout << "All 11 functional tests passed successfully.\n";
    return 0;
}