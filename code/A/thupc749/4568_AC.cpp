#include <bits/stdc++.h>
using namespace std;

int T;
string A, B;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    cin >> T;
    while (T--) {
        int cntA[26] = {0}, cntB[26] = {0};
        cin >> A >> B;
        for (int i = 0; i < A.size(); i++) cntA[A[i] - 'a']++;
        for (int i = 0; i < B.size(); i++) cntB[B[i] - 'a']++;

        bool f = 1;
        for (int i = 0; i < 26; i++) {
            if (cntA[i] % 2 != cntB[i] % 2) {
                f = 0;
                break;
            }
        }
        if (f) cout << '1';
        else cout << '0';
    }
    cout << "\n";
    return 0;
}