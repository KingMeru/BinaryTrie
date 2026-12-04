#include <iostream>
#include <string>
#include <sstream>
using namespace std;

#include "BinaryTrie.h"
#include <vector>

BinaryTrie::BinaryTrie() : root(new Node()) { }

BinaryTrie::~BinaryTrie() {
    delete root; 
}
/*
    Method:add
    Purpose: Adds an IP address to the binary trie.
    Input: A reference to a 32-bit unsigned integer representing the IP address to be added.
    Output: None.
*/
void BinaryTrie::add(uint32_t& ip) {
    int bitPos = 31; // Start from the most significant bit
    Node* currentNode = root;

    for(int i = bitPos; i >= 0; --i) {

        unsigned char bit = getBit(ip, i);

        if(bit == 0) {

            if(currentNode->left == nullptr) {
                currentNode->left = new Node();
                currentNode->left->data = 0;
            } 
            currentNode = currentNode->left;

        } else {

            if(currentNode->right == nullptr) {
                currentNode->right = new Node();
                currentNode->right->data = 1;
            } 
            currentNode = currentNode->right;
        }
    }
}

/*
    Method: del
    Purpose: Deletes an IP address from the binary trie.
    Input: A reference to a 32-bit unsigned integer representing the IP address to be deleted.
    Output: None.
*/
void BinaryTrie::del(uint32_t& ip) {
    // Create a vector to store the path from the root to the leaf node
    vector<Node*> path;

    Node* currentNode = root;
    path.push_back(root); // root is path[0]

    for (int i = 31; i >= 0; --i) {

        unsigned char bit = getBit(ip, i);

        if (bit == 0) {
            if (currentNode->left == nullptr) return; // not found

            currentNode = currentNode->left;

        } else {
            if (currentNode->right == nullptr) return; // not found

            currentNode = currentNode->right;
        }

        path.push_back(currentNode); // path[31] is the leaf
    }

    // Walk from the leaf up toward the root (never delete root itself)
    for (int i = (int)path.size() - 1; i > 0; --i) {

        Node* node = path[i];

        // If the node has children, we cannot delete it
        if (node->left != nullptr || node->right != nullptr) {
            break; 
        }

        // Remove the node from its parent
        Node* parent = path[i - 1];
        if (parent->left == node) {
            parent->left = nullptr;

        } else {
            parent->right = nullptr;
        }

        // Delete the node
        delete node;
    }
}

/*
    Method: search
    Purpose: Searches for an IP address in the binary trie.
    Input: A reference to a 32-bit unsigned integer representing the IP address to be searched.
    Output: Returns true if the IP address is found, false otherwise.
*/
bool BinaryTrie::search(uint32_t& ip) {
    Node* currentNode = root;

    for(int i = 31; i >= 0; --i) {
        unsigned char bit = getBit(ip, i);

        if(bit == 0) {
            if(currentNode->left == nullptr) {
                return false; // IP not found
            }
            currentNode = currentNode->left;

        } else {
            if(currentNode->right == nullptr) {
                return false; // IP not found
            }
            currentNode = currentNode->right;
        }
    }

    return true; // IP found
}

/*
    Method: longestPrefix
    Purpose: Finds the length of the longest prefix match for an IP address in the binary trie.
    Input: A reference to a 32-bit unsigned integer representing the IP address to be checked.
    Output: Returns the length of the longest prefix match.
*/
int BinaryTrie::longestPrefix(uint32_t& ip) {
    Node* currentNode = root;
    int prefixLength = 0;

    for(int i = 31; i >= 0; --i) {
        unsigned char bit = getBit(ip, i);
        if(bit == 0) {
            if(currentNode->left != nullptr) {
                prefixLength++;
            } else {
                return prefixLength;
            }
            
            currentNode = currentNode->left;

        } else {
            if(currentNode->right != nullptr) {
                prefixLength++;
            } else {
                return prefixLength;
            }
            
            currentNode = currentNode->right;
            
        }
    }
    

    return prefixLength;
}

/*
    Method: getBit
    Purpose: Retrieves the bit at a specific position in a 32-bit unsigned integer.
    Input: A reference to a 32-bit unsigned integer and the position of the bit to retrieve.
    Output: Returns the value of the bit (0 or 1) at the specified position.
*/
unsigned char BinaryTrie::getBit(uint32_t& num, int pos) {
    unsigned char gottenBit;
    gottenBit = ((num & (1 << pos)) >> pos);
    
    return (gottenBit);
}

/*
    Method: storeIP
    Purpose: Converts a string representation of an IP address to a 32-bit unsigned integer.
    Input: A reference to a string representing the IP address.
    Output: Returns the 32-bit unsigned integer representing the IP address.
*/
uint32_t BinaryTrie::storeIP(string& ip) {
    uint32_t ipValue = 0;
    // Use stringstream to split the IP address into its four octets
    stringstream ss(ip);
    // Store each octet of the IP address
    string part;
    int count = 0;

    while (getline(ss, part, '.')) {
        try {
            uint8_t val = stoi(part);
            shiftBits(ipValue, val, 32 - (count * 8) - 8);
            count++;

        } catch (...) {
            // Handle invalid input
            return 0;
        }
    }

    return ipValue;
}

/*
    Method: shiftBits
    Purpose: Shifts the bits of a 32-bit unsigned integer to the left and performs a bitwise OR operation.
    Input/Output parameter:(uint32_t& num) A reference to a 32-bit unsigned integer that will be modified to store the IP section.
    Input parameter: (uint32_t val) The IP section to be stored in the 32-bit unsigned integer.
    Input parameter: (int pos) The position to shift the bits to based on its section in the IP address.
    Output: None (modifies the input integer directly).
*/
void BinaryTrie::shiftBits(uint32_t& num, uint32_t val, int pos) {
    val <<= pos;
    
    num |= val;
}

/*
    Method: isValidIP
    Purpose: Validates if a string represents a valid IP address.
    Input: A reference to a string representing the IP address.
    Output: Returns true if the IP address is valid, false otherwise.
*/
bool BinaryTrie::isValidIP(const string& ip) {
  if (ip.empty()) return false;

    stringstream ss(ip);
    string part;
    int count = 0;

    while (getline(ss, part, '.')) {
        try {
            size_t pos;
            int val = stoi(part, &pos);

            // Ensure the entire part is a valid integer
            if (pos != part.length()) return false;

            if (val < 0 || val > 255) return false;
            count++;
        } catch (...) {
            return false;
        }
    }

    return count == 4;
}