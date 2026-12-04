#include <iostream>
#include <fstream>
using namespace std;

#include "BinaryTrie.h"

//Utility function to trim whitespace from a string
void trim(string& s);

int main(int argc, const char* argv[]) {
    BinaryTrie trie;

    // Check if the correct number of command-line arguments is provided
    if (argc != 2) {
        cout << "Not enough arguments provided."<< endl;
        return 1;
    }

    // Check if a file was provided
    string filename = argv[1];
    trim(filename);

    if (filename == "") {
        cout << "Usage: " << argv[0] << " <textfile>\n";
        return 1;
    }

    // Open the text file for reading
    ifstream file(argv[1]);

    if (!file.is_open()) {
        cerr << "Error: Could not open file " << argv[1] << '\n';
        return 1;
    }

    string line;
    while (getline(file, line)) {
        // Trim whitespace from the line
        trim(line);

        if(line == "END") {
            break; 
        }

        if (line.empty()) {
            // Skip empty lines
            continue;
        }

        //Extract the command
        char command = line[0];

        // Extract the IP address from line
        string ip = line.substr(2, line.length() - 2);

        // Confirm the ip is valid before proceeding
        if (!trie.isValidIP(ip)) {
            cout << "Invalid IP address: " << ip << endl;
            continue;
        }

        // Store the IP address as a uint32_t
        uint32_t ipValue = trie.storeIP(ip);

        switch (command) {
            // Add IP address to the trie
            case 'a':
                trie.add(ipValue);
                break;
            // Delete IP address from the trie    
            case 'r':
                trie.del(ipValue);
                break;
            // Search for IP address in the trie  
            case 's':
                if (trie.search(ipValue)) {
                    cout << "FOUND"<< endl;
                } else {
                    cout << "NOT FOUND"<< endl;
                }
                break;
            // Retrieve the longest prefix match for the given IP address    
            case 'p':
                int prefixLength;
                prefixLength = trie.longestPrefix(ipValue);
                cout <<prefixLength<< endl;
                break;
            // Unknown command handling
            default:
                cerr << "Unknown command: " << command << '\n';
                break;
        }
    }
    file.close();
}

/*
    Method: trim
    Purpose: Removes leading and trailing whitespace from a string.
    Input/Output parameter: (string& s) A reference to a string that will be modified to remove whitespace.
    Output: None (modifies the input string directly).
*/
void trim(string& s) {
    const char* whitespace = " \t\n\r\f\v";

    //erase the leading whitespace
    s.erase(0, s.find_first_not_of(whitespace));

    //erase the trailing whitespace
    s.erase(s.find_last_not_of(whitespace) + 1);
}