#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <iomanip>
#include <climits>

using namespace std;


int main() {
    string data;
    vector<string> rows;
    string currentRow;

    // Read in file
    ifstream file("graph.csv");
    getline(file, data);
    file.close();

    // Split the data based on delimators such as space or semicolon
    currentRow = "";
    for (char c: data) {
        // If we hit a delim
        if (c == ';' || c == ' ') {
            if (!currentRow.empty()) {
                rows.push_back(currentRow); // Add the current row to rows
            }
            currentRow = "";
        }
        else {
            currentRow += c; // Add character to the row
        }
    }
    if (!currentRow.empty()) {
        rows.push_back(currentRow);
    }

    int number_of_rows = rows.size();

    // Parse rows and map edge cost for nodes and store in a dictionary
    map<char, map<char, int>> graph;
    for (int i = 0; i < number_of_rows; ++i) {
        char from = 'A' + i; // convert index to letter
        string cell = "";
        int j = 0;

        for (int k = 0; k < rows[i].length(); ++k) { // build the cell with values one by one until comma is hit
            char c = rows[i][k];
            if (c == ',') {
                // cell complete if comma is hit
                if (!cell.empty()) {
                    char to = 'A' + j;
                    graph[from][to] = stoi(cell);
                }
                ++j;
                cell = "";
            }
            else {
                cell += c; // build the current number until comma is hit
            }
        }
        // last cell with no comma after it
        if (!cell.empty()) {
            char to = 'A' + j;
            graph[from][to] = stoi(cell);
        }
    }

    // Our version of dijkstras
    map<char, int> distance; // distance from A to each node
    map<char, char> previous; // previous node on the best path
    map<char, bool> visited;  // nodes that are finalized
    string spanning_tree = "";

    // initalize every node to infinite
    for (int i = 0; i < number_of_rows; ++i) {
        char node = 'A' + i;
        distance[node] = INT_MAX;
        visited[node] = false;
    }

    // source node
    distance['A'] = 0;

    for (int i = 0; i < number_of_rows; ++i) {
        char next = '\0'; // holds the node we pick this iteration but initalized with null
        // check if any nodes nearby have the cost of 9 == last digit of my id
        for (int j = 0; j < number_of_rows; ++j) {
            char node = 'A' + j;
            if (!visited[node] && distance[node] == 9) {
                next = node;
                break;
            }
        }

        // no exact cost of 9 then we pick an univisted node with the lowest cost
        if (next == '\0') {
            int minimum_cost = INT_MAX;
            for (int j = 0; j < number_of_rows; ++j) {
                char node = 'A' + j;
                if (!visited[node] && distance[node] < minimum_cost) {
                    minimum_cost = distance[node];
                    next = node;
                }
            }
        }

        // vist the node
        visited[next] = true;
        spanning_tree += next;

        // relax neighbors
        for (int j = 0; j < number_of_rows; ++j) {
            char neighbor = 'A' + j;
            if (!visited[neighbor] && graph[next].count(neighbor)) { // see if we visited already or not
                int cost = graph[next][neighbor]; // cost of edge of neighbor
                if (distance[next] + cost < distance[neighbor]) {
                    distance[neighbor] = distance[next] + cost;
                    previous[neighbor] = next;
                }
            }
        }
    }

    // Output table printed to console and .txt
    ofstream outFile("output.txt");
    cout << "Initial Distance Table:" << endl;
    outFile << "Initial Distance Table:" << endl;

    for ( int i = 0; i < number_of_rows; ++i) {
        char from = 'A' + i;
        for (int j = 0; j < number_of_rows; ++j) {
            char to = 'A' + j;
            if (graph[from].count(to)) { // if there is an edge that exists
                cout << setw(4) << graph[from][to]; // setw makes it four wide and right aligned
                outFile << setw(4) << graph[from][to];
            }
            else {
                cout << "    ";
                outFile << "    ";
            }
        }
        cout << endl;
        outFile << endl;
    }
    // Output results printed to console and .txt
    cout << "Dijkstra Results:" << endl;
    outFile << "Dijkstra Results:" << endl;
    cout << "Spanning Tree: " << spanning_tree << endl;
    outFile << "Spanning Tree: " << spanning_tree << endl;
    cout << "(Destination, Previous node, Distance)" << endl;
    outFile << "(Destination, Previous node, Distance)" << endl;

    for (int i = 1; i < number_of_rows; ++i) {
        char node = 'A' + i;
        cout << "(" << node << "," << previous[node] << "," << distance[node] << ")" << endl;
        outFile << "(" << node << "," << previous[node] << "," << distance[node] << ")" << endl;
    }
    outFile.close();
}
