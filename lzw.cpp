#include "lzw.h"
#include <map>

vector<int> lzw_encode(const vector<int>& input) {

    map<vector<int>, int> dict;
    for (int i = 0; i < 256; i++)
        dict[{i}] = i;

    vector<int> result;
    vector<int> w;
    int code = 256;

    for (int k : input) {
        vector<int> wk = w;
        wk.push_back(k);

        if (dict.count(wk))
            w = wk;
        else {
            result.push_back(dict[w]);
            dict[wk] = code++;
            w = {k};
        }
    }

    if (!w.empty())
        result.push_back(dict[w]);

    return result;
}

vector<int> lzw_decode(const vector<int>& input) {

    map<int, vector<int>> dict;
    for (int i = 0; i < 256; i++)
        dict[i] = {i};

    int code = 256;

    vector<int> w = dict[input[0]];
    vector<int> result = w;

    for (size_t i = 1; i < input.size(); i++) {

        vector<int> entry;

        if (dict.count(input[i]))
            entry = dict[input[i]];
        else {
            entry = w;
            entry.push_back(w[0]);
        }

        result.insert(result.end(), entry.begin(), entry.end());

        vector<int> newEntry = w;
        newEntry.push_back(entry[0]);
        dict[code++] = newEntry;

        w = entry;
    }

    return result;
}