#ifndef BINARY_TRIE_H
#define BINARY_TRIE_H

class BinaryTrie
{
    class Node 
    {
        public:
            ~Node() 
            {
                delete left;
                delete right;
            }

            int data;
            Node* left;
            Node* right;
    };
    
    public:
        BinaryTrie();
        ~BinaryTrie();
        void add(uint32_t& ip);
        void del(uint32_t& ip);
        uint32_t storeIP(string& ip);
        bool isValidIP(const string& ip);
        bool search(uint32_t& ip);
        int longestPrefix(uint32_t& ip);
    
    private:
        unsigned char getBit(uint32_t& num, int pos);
        void shiftBits(uint32_t& num, uint32_t val, int pos);
        Node* root;
};

#endif