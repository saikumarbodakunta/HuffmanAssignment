#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

// Structure representing a node in the Huffman Tree
struct HuffmanNode {
    char character;
    int frequency;
    HuffmanNode *left, *right;

    HuffmanNode(char c, int f) {
        character = c;
        frequency = f;
        left = right = nullptr;
    }
};

// Comparator for the priority queue (to sort by smallest frequency)
struct CompareNodes {
    bool operator()(HuffmanNode* a, HuffmanNode* b) {
        return a->frequency > b->frequency;
    }
};

// Recursive function to generate Huffman Codes
void generateCodes(HuffmanNode* root, string code) {
    if (!root) return;

    // Leaf node
    if (!root->left && !root->right) {
        cout << root->character << ": " << code << endl;
        return;
    }

    // Go left with '0', right with '1'
    generateCodes(root->left, code + "0");
    generateCodes(root->right, code + "1");
}

// Function to build Huffman Tree
void buildHuffmanTree(string chars, vector<int> freq) {
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, CompareNodes> pq;

    // Step 1: Create leaf nodes for all characters
    for (size_t i = 0; i < chars.size(); i++) {
        pq.push(new HuffmanNode(chars[i], freq[i]));
    }

    // Step 2: Build the tree
    while (pq.size() > 1) {
        HuffmanNode* left = pq.top(); pq.pop();
        HuffmanNode* right = pq.top(); pq.pop();

        HuffmanNode* merged = new HuffmanNode('#', left->frequency + right->frequency);
        merged->left = left;
        merged->right = right;

        pq.push(merged);
    }

    // Step 3: Print the Huffman codes
    HuffmanNode* root = pq.top();
    cout << "Huffman Codes:\n";
    generateCodes(root, "");
}

int main() {
    string letters = "abcdef";
    vector<int> frequencies = {5, 9, 12, 13, 16, 45};

    buildHuffmanTree(letters, frequencies);
    return 0;
}
