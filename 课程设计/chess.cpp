#include "chess.h"
int chess[n + 1][n + 1];
// black first (0), white second (1).
struct Pat { int code, len, score; };
const Pat PATS[] = {
    {11111,5,200000000},
    {11110,6,1000000},
    {101110,7,100000},{110110,7,100000},{111010,7,100000},
    {11110,5,100000},{1111,5,100000},{11011,5,100000},{10111,5,100000},{11101,5,100000},
    {11100,6,8000},{1110,6,8000},{10110,6,8000},{11010,6,8000},
    {1112,6,500},{211100,6,500},{10112,6,500},{211010,6,500},{11012,6,500},{201110,6,500},
    {1100,6,300},{11000,6,300},{110,6,300},{10100,6,300},{1010,6,300},{10010,6,300},
    {112,6,50},{211000,6,50},{1012,6,50},{210100,6,50},{10012,6,50},{201010,6,50},
    {210,6,10},{12000,6,10},
};
unordered_map<unsigned long long, int>mp;
unordered_map<int, int>VP;
void vpinit() {
    for (auto [code, len, score] : PATS) {
        int off = len == 5 ? 0 : (len == 6 ? 100000 : 1000000);
        VP[off + code] = score;
    }
};
int code3(int x, int o) {
    return x == -1 ? 0 : (x == o ? 1 : 2);
}
int valuearray(vector<int>v, int o) {
    unsigned long long key = v.size();
    for (int x : v) key = key * 3 + code3(x, o);
    auto it = mp.find(key);
    if (it != mp.end()) return it->second;
    int sum = 0, w5 = 0, w6 = 0, w7 = 0, sz = v.size();
    for (int i = 0; i < sz; ++i) {
        int d = code3(v[i], o);
        w5 = (w5 * 10 + d) % 100000;
        w6 = (w6 * 10 + d) % 1000000;
        w7 = (w7 * 10 + d) % 10000000;
        if (i >= 4) {
            auto p = VP.find(w5);
            if (p != VP.end()) sum += p -> second;
        }
        if (i >= 5) {
            auto p = VP.find(100000 + w6);
            if (p != VP.end()) sum += p -> second;
        }
        if (i >= 6) {
            auto p = VP.find(1000000 + w7);
            if (p != VP.end()) sum += p -> second;
        }
    }
    mp[key] = sum;
    return sum;
}
int valueo(int o) {
    int value = 0;
    for (int i = 1; i <= n; ++i) {
        vector<int>v(n);
        for (int j = 1; j <= n; ++j) {
            v[j - 1] = chess[i][j];
        }
        value += valuearray(v, o);
    }
    for (int i = 1; i <= n; ++i) {
        vector<int>v(n);
        for (int j = 1; j <= n; ++j) {
            v[j - 1] = chess[j][i];
        }
        value += valuearray(v, o);
    }
    vector<int>v1[2 * (n + 1)], v2[2 * (n + 1)];
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            v1[i + j].emplace_back(chess[i][j]);
            v2[i - j + n].emplace_back(chess[i][j]);
        }
    }
    for (int i = 0; i < 2 * (n + 1); ++i) {
        value += valuearray(v1[i], o);
        value += valuearray(v2[i], o);
    }
    return value;
}
void playo(int x, int y, int o) {
    chess[x][y] = o;
     if (o == 0) {
         setcolor(BLACK);
         setfillcolor(BLACK);
         fillcircle(X / (n + 1) * x, Y / (n + 1) * y, 12);
     } else if (o == 1) {
         setcolor(BLACK);
         setfillcolor(WHITE);
         fillcircle(X / (n + 1) * x, Y / (n + 1) * y, 12);
     }
}