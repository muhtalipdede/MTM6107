#include "huffman.h"
#include <queue>

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

void buildCodes(Node* node, vector<bool> path, map<int, vector<bool>>& codes) {
    if (!node) return;

    if (!node->left && !node->right)
        codes[node->val] = path;

    path.push_back(0);
    buildCodes(node->left, path, codes);
    path.pop_back();

    path.push_back(1);
    buildCodes(node->right, path, codes);
}

void Huffman::buildTree(map<int,int>& f) {

    freq = f;

    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (auto& p : freq)
        pq.push(new Node{p.first, p.second, nullptr, nullptr});

    while (pq.size() > 1) {
        Node* l = pq.top(); pq.pop();
        Node* r = pq.top(); pq.pop();
        pq.push(new Node{-1, l->freq + r->freq, l, r});
    }

    root = pq.top();
    buildCodes(root, {}, codes);
}

vector<bool> Huffman::encode(const vector<int>& data) {

    for (int x : data)
        freq[x]++;

    buildTree(freq);

    vector<bool> bits;

    for (int x : data)
        for (bool b : codes[x])
            bits.push_back(b);

    return bits;
}

vector<int> Huffman::decode(const vector<bool>& bits) {

    vector<int> result;
    Node* node = root;

    for (bool b : bits) {
        node = b ? node->right : node->left;

        if (!node->left && !node->right) {
            result.push_back(node->val);
            node = root;
        }
    }

    return result;
}