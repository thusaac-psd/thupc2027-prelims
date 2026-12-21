#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

string a, b;
int t;
const int maxN = 1e5;
int output[maxN + 10];

int cnt1[maxN + 10];
int cnt2[maxN + 10];

void solve(int id) {
    cin >> a >> b;
    if (a.size() % 2 != b.size() % 2) {
        output[id] = 0;
        return;
    }

    for (int i = 0; i < 26; i++) cnt1[i] = 0, cnt2[i] = 0;
    for (auto c : a) cnt1[c - 'a']++;
    for (auto c : b) cnt2[c - 'a']++;
    for (int i = 0; i < 26; i++) {
        if (cnt1[i] % 2 != cnt2[i] % 2) {
            output[id] = 0;
            return;
        }
    }
    output[id] = 1;
}


int main() {
    std::ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> t;
    for (int i = 1; i <= t; i++) {
        solve(i);
    }
    for (int i = 1; i <= t; i++) {
        cout << output[i];
    }
    cout << endl;
    return 0;
}


