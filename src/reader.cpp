#include "reader.h"

#include <fstream>
#include <iostream>

using namespace std;

vector<string> readFile(const string &filename)
{
    ifstream file(filename);

    vector<string> lines;

    if (!file.is_open())
    {
        cerr << "Error: cannot open file " << filename << endl;
        return lines;
    }

    string line;

    while (getline(file, line))
    {
        lines.push_back(line);
    }

    file.close();

    return lines;
}