#include <iostream>
#include <fstream>
#include <vector>

using namespace std;


int main() {
    string data;
    vector<string> rows;
    string currentRow;

    // Read in file
    ifstream file('graph.csv');
    getline(file, data);
    file.close();

    // Split the data based on delimators such as space or semicolon
    currentRow = '';
    for (char c: data) {
        // If we hit a delim
        if (c == 'r' || c == ' ') {
            if (!currentRow.empty()) {
                rows.push_back(currentRow); // Add the current row to rows
            }
            else {
                currentRow = '';
            }
        }
        else {
            currentRow += c; // Add to the row
        }
    }
}
