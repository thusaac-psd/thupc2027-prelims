#include<bits/stdc++.h>
#define int long long
using namespace std;
int T;
using pii = pair<int, int>;
pii A[3], B[3], C[3];
pii operator+ (pii x, pii y) {
    return {x.first + y.first, x.second + y.second};
}
pii operator- (pii x, pii y) {
    return {x.first - y.first, x.second - y.second};
}
void solve() {
    for (int i = 0; i < 3; i++) {
        cin >> A[i].first >> A[i].second;
    }
    for (int i = 0; i < 3; i++) {
        cin >> B[i].first >> B[i].second;
    }
    for (int i = 0; i < 3; i++) {
        pii pos = B[i] - A[1];
        pii p = A[0] - A[1], q = A[2] - A[1];
        int t2 = q.first * p.second - p.first * q.second;
        int t1 = pos.first * p.second - pos.second * p.first;
        if (t1 % t2 != 0) {
            cout << "No" << endl;
            return;
        }
        int b = t1 / t2;

        int t4 = p.first * q.second - p.second * q.first;
        int t3 = pos.first * q.second - pos.second * q.first;

        if (t3 % t4) {
            cout << "No" << endl;
            return;
        }
        int a = t3 / t4;
        if (((1 - a + b) % 3 + 3) % 3 != i) {
            cout << "No" << endl;
            return;
        }
        C[i] = {a, b};
    }
    bool flg = true;
    vector<int> dis;
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            int H = abs(C[j].first - C[i].first) + abs(C[j].second - C[i].second);
            if (H == 2) {
                if (C[j].first - C[i].first + C[j].second - C[i].second != 0) {
                    cout << "No" << endl; 
                    return;
                }
            }
            dis.push_back(H);
        }
    }
    sort(dis.begin(), dis.end());
    vector<int> OK = {1, 1, 2};
    if (dis == OK) cout << "Yes" << endl;
    else cout << "No" << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(false);
    cin >> T;
    while (T--) solve();
    return 0;
}