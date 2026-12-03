#include "search.h"
#include <vector>
#include <string>

using namespace std;

vector<int> simpleSearch(
    const vector<string> &data,
    const string &pattern)
{
    vector<int> result;

    for (int i = 0; i < data.size(); i++)
    {
        if (data[i].find(pattern) != string::npos)
        {
            result.push_back(i + 1);
        }
    }

    return result;
}

int countMatches(
    const vector<string> &data,
    const string &pattern)
{
    int count = 0;

    for (int i = 0; i < data.size(); i++)
    {
        if (data[i].find(pattern) != string::npos)
        {
            count++;
        }
    }
    return count;
}