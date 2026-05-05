// lzw.h
#pragma once
#include <vector>
using namespace std;

vector<int> lzw_encode(const vector<int>& input);
vector<int> lzw_decode(const vector<int>& input);