#pragma once
#include <vector>
#include <map>
using namespace std;

struct Node {
    int val;
    int freq;
    Node *left, *right;
};

class Huffman {
public:
    map<int,int> freq;
    map<int, vector<bool>> codes;
    Node* root = nullptr;

    vector<bool> encode(const vector<int>& data);
    vector<int> decode(const vector<bool>& bits);

    void buildTree(map<int,int>& freq);
};