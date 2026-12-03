#include "reader.h"

#include <fstream>

using namespace std;

vector<string> readFile(const string &filename)
{
    vector<string> data;

    ifstream file(filename);

    string line;

    while (getline(file, line))
    {
        data.push_back(line);
    }

    return data;
}