#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 105;

int n;
int f[N];
string s;

int main() {
    cin >> n;
    if(n == 1) {
        cout << "0\n";
        cout.flush();
        cout << "1\n";
        cout.flush();
        return 0;
    }
    cout << (n + 1) / 2 << '\n';
    cout.flush();
    for(int i = 1; i <= (n + 1) / 2; i++) {
        cout << i << ' ' << i + (n / 2) - 1 << '\n';
        cout.flush();
    }
    cin >> s;
    int l = 1, r = n;
    for(int i = 1; i <= (n + 1) / 2; i++) {
        if(s[i - 1] == '1') {
            l = max(l, i), r = min(r, i + (n / 2) - 1);
        }
        else if(s[i - 1] == '0') {
            if(i + (n / 2) <= r)
                l = max(l, i + (n / 2));
        }
    }
    cout << l << '\n';
    cout.flush();
    return 0;
}