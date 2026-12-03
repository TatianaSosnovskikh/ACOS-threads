#include <iostream>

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

    vector<int> result = simpleSearch(data, pattern);

    cout << endl;
    cout << "Occurrences: " << result.size() << endl;
    cout << "Lines:" << endl;

    for (int number : result)
    {
        cout << number << endl;
    }

    cout << endl;
    cout << "Matching lines:" << endl;

    for (int number : result)
    {
        cout << number << ": " << data[number - 1] << endl;
    }

    return 0;
}