#include<bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    for(int i = 1; i <= m; i++) {
        cout << i << ' ' << i + m - 1 << endl;
    }

    string A;
    cin >> A;
    A = ' ' + A;
    vector<int> cov(n + 1);
    for(int i = 1; i <= m; i++) {
        int l = i, r = i + m - 1;
        if(A[i] == '1') {
            cov[l]++;
            if(r < n) cov[r + 1]--;
        } else {
            cov[1]++;
            cov[l]--;
            if(r < n) cov[r + 1]++;
        }
    }
    for(int i = 1; i <= n; i++) {
        cov[i] += cov[i - 1];
        if(cov[i] == m) {
            cout << i << endl;
            break;
        }
    }
    return 0;
}