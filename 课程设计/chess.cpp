#include "chess.h"
int chess[n + 1][n + 1];
// black first (0), white second (1).
struct Pat {
    const char* s;
    int score;
};
static const Pat PATS[] = {
    {"11111",200000000},
    {"011110",1000000},
    {"0101110",100000},{"0110110",100000},{"0111010",100000},
    {"11110",100000},{"01111",100000},{"11011",100000},{"10111",100000},{"11101",100000},
    {"011100",8000},{"001110",8000},{"010110",8000},{"011010",8000},
    {"001112",500},{"211100",500},{"010112",500},{"211010",500},{"011012",500},{"201110",500},
    {"001100",300},{"011000",300},{"000110",300},{"010100",300},{"001010",300},{"010010",300},
    {"000112",50},{"211000",50},{"001012",50},{"210100",50},{"010012",50},{"201010",50},
    {"000210",10},{"012000",10},
};
int valuearray(vector<int>v, int o) {
    string s(v.size(), '0');
    for (int i = 0; i < v.size(); ++i) {
        s[i] = (v[i] == o ? '1' : v[i] == -1 ? '0' : '2');
    }
    int sum = 0;
    for (auto& [t, score] : PATS) {
        for (size_t pos = 0; (pos = s.find(t, pos)) != string::npos; ++pos) {
            sum += score;
        }
    }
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