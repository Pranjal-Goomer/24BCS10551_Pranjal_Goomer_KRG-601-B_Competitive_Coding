#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;

// Huffman Tree Node
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = right = nullptr;
    }
};

// Comparison object for min-heap
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Traverse Huffman Tree and store codes
void encode(Node* root, string code, unordered_map<char, string>& huffmanCode) {
    if (!root)
        return;

    if (!root->left && !root->right) // Leaf node
        huffmanCode[root->ch] = code;

    encode(root->left, code + "0", huffmanCode);
    encode(root->right, code + "1", huffmanCode);
}

// Decode the encoded string
string decode(Node* root, string encodedStr) {
    string result = "";
    Node* current = root;
    for (char bit : encodedStr) {
        if (bit == '0')
            current = current->left;
        else
            current = current->right;

        if (!current->left && !current->right) {
            result += current->ch;
            current = root;
        }
    }
    return result;
}

// Display Huffman Tree sideways
void printTree(Node* root, string indent = "", bool last = true) {
    if (!root) return;

    cout << indent;
    if (last) {
        cout << "R----";
        indent += "     ";
    } else {
        cout << "L----";
        indent += "|    ";
    }

    if (root->ch != '\0')
        cout << root->ch << "(" << root->freq << ")" << endl;
    else
        cout << "*" << "(" << root->freq << ")" << endl;

    printTree(root->left, indent, false);
    printTree(root->right, indent, true);
}

// Build Huffman Tree
Node* buildHuffmanTree(string text, unordered_map<char, string>& huffmanCode) {
    unordered_map<char, int> freq;
    for (char ch : text)
        freq[ch]++;

    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (auto pair : freq)
        pq.push(new Node(pair.first, pair.second));

    while (pq.size() != 1) {
        Node *left = pq.top(); pq.pop();
        Node *right = pq.top(); pq.pop();

        Node *newNode = new Node('\0', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        pq.push(newNode);
    }

    Node* root = pq.top();

    encode(root, "", huffmanCode);
    return root;
}

int main() {
    string text;
    cout << "Enter a string to encode using Huffman Algorithm: ";
    getline(cin, text);

    unordered_map<char, string> huffmanCode;
    Node* root = buildHuffmanTree(text, huffmanCode);

    cout << "\nHuffman Tree:\n";
    printTree(root);

    cout << "\nHuffman Codes:\n";
    for (auto pair : huffmanCode)
        cout << pair.first << " : " << pair.second << '\n';

    string encodedStr = "";
    for (char ch : text)
        encodedStr += huffmanCode[ch];

    cout << "\nOriginal Text: " << text << '\n';
    cout << "Encoded String: " << encodedStr << '\n';
    cout << "Decoded String: " << decode(root, encodedStr) << '\n';

    return 0;
}
