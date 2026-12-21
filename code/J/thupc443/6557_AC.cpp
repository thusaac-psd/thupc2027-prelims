#include <bits/stdc++.h>
using namespace std;
int n;
string s;
void solve() {
    cin >> n >> s;
    auto tmp = s;
    if (count(s.begin(), s.end(), '1') == 0) {
        cout << "0\n\n";
        return ;
    }
    s = " " + s;
    for (int i = 1; i <= n; i++) s[i] -= '0';
    vector<int> ans;
    int L = -1, R;
    if (s[1] == 1 && s[2] == 1 && s[3] == 1) {
        ans.push_back(2);
        s[1] = s[2] = s[3] = 0;
        L = 0, R = 4;
    } else if (s[n - 1] == 1 && s[n] == 1 && s[n - 2] == 1) {
        ans.push_back(n - 1);
        s[n - 1] = s[n] = s[n - 2] = 0;
        L = n - 3, R = n + 1;
    } else if (s[1] == 1 && s[2] == 1) {
        ans.push_back(1);
        s[1] = s[2] = 0;
        L = 0, R = 3;
    } else if (s[n - 1] == 1 && s[n] == 1) {
        ans.push_back(n);
        s[n - 1] = s[n] = 0;
        L = n - 2, R = n + 1;
    } else if (s[1] == 0 && s[2] == 0) {
        if (n >= 4 && s[3] == 1 && s[4] == 1 && (n == 4 || s[5] == 0)) {
            ans.push_back(1);
            ans.push_back(3);
            s[1] = 1, s[2] = s[3] = s[4] = 0;
            L = 1, R = 5;
        } else {
            for (int i = 1; i <= n; i++) {
                if (s[i] == 1) {
                    L = 0, R = i;
                    break;
                }
            }
        }
    } else if (s[n - 1] == 0 && s[n] == 0) {
        if (n >= 4 && s[n - 2] == 1 && s[n - 3] == 1 && (n == 4 || s[n - 4] == 0)) {
            ans.push_back(n);
            ans.push_back(n - 2);
            s[n] = 1, s[n - 1] = s[n - 2] = s[n - 3] = 0;
            L = n - 4, R = n;
        } else {
            for (int i = n; i >= 1; i--) {
                if (s[i] == 1) {
                    L = i, R = n + 1;
                    break;
                }
            }
        }
    } else {
        for (int i = 3; i <= n; i++) {
            if (s[i] == s[i - 1] && s[i - 1] == s[i - 2]) {
                L = i - 3, R = i + 1;
                if (s[i] == 1) {
                    ans.push_back(i - 1);
                    s[i] = s[i - 1] = s[i - 2] = 0;
                }
                break;
            }
        }
    }
    if (L == -1) {
        cout << "-1\n";
        return ;
    }
    // if (tmp == "10001") {
    //     cerr << "";
    // }
    while (L != 0 || R != n + 1) {
        if (L && s[L] == 0) {
            L--;
            continue;
        }
        if (R <= n && s[R] == 0) {
            R++;
            continue;
        }
        if (L >= 3 && s[L] == 1 && s[L - 1] == 1 && s[L - 2] == 1) {
            ans.push_back(L - 1);
            s[L] = s[L - 1] = s[L - 2] = 0;
            continue;
        }
        if (R <= n - 2 && s[R] == 1 && s[R + 1] == 1 && s[R + 2] == 1) {
            ans.push_back(R + 1);
            s[R] = s[R + 1] = s[R + 2] = 0;
            continue;
        }
        if (L == 0) {
            if (R == n - 1 && s[n] == 1) {
                ans.push_back(n);
                s[R] = s[R + 1] = 0;
                continue;
            }
            if (R >= 4 && R <= n - 1 && s[R] == 1 && s[R + 1] == 1) {
                s[R] = s[R + 1] = 0;
                ans.push_back(2);
                ans.push_back(R);
                ans.push_back(1);
                continue;
            }
            if (R <= n && s[R] == 1) {
                s[R] = 0;
                ans.push_back(R - 2);
                ans.push_back(R - 1);
                continue;
            }
        }
        if (R == n + 1) {
            if (L == 2 && s[L - 1] == 1) {
                ans.push_back(1);
                s[L] = s[L - 1] = 0;
                continue;
            }
            if (L <= n - 3 && L >= 2 && s[L] == 1 && s[L - 1] == 1) {
                s[L] = s[L - 1] = 0;
                ans.push_back(n - 1);
                ans.push_back(L);
                ans.push_back(n);
                continue;
            }
            if (L >= 1 && s[L] == 1) {
                s[L] = 0;
                ans.push_back(L + 2);
                ans.push_back(L + 1);
                continue;
            }
        }
        bool fl = 0, fr = 0;
        if (L >= 2 && s[L] == s[L - 1]) fl = 1;
        if (R <= n - 1 && s[R] == s[R + 1]) fr = 1;
        if (fl == 1 && fr == 1 && R == n - 1) {
            ans.push_back(R - 2);
            ans.push_back(R - 1);
            ans.push_back(L);
            s[L] = s[R] = s[L - 1] = 0;
            continue;
        }
        if (fl == 1 && fr == 1) {
            ans.push_back(L + 2);
            ans.push_back(L + 1);
            ans.push_back(R);
            s[L] = s[R] = s[R + 1] = 0;
            continue;
        }
        if (fl == 0 && fr == 1) {
            ans.push_back(L + 2);
            ans.push_back(L + 1);
            ans.push_back(R);
            s[L] = s[R] = s[R + 1] = 0;
            continue;
        }
        if (fl == 1 && fr == 0) {
            ans.push_back(R - 2);
            ans.push_back(R - 1);
            ans.push_back(L);
            s[L] = s[R] = s[L - 1] = 0;
            continue;
        }
        if (fl == 0 && fr == 0 && L == 1) {
            ans.push_back(R - 2);
            ans.push_back(R - 1);
            s[R] = 0;
            s[L + 1] = 1;
            L++;
            continue;
        }
        if (fl == 0 && fr == 0) {
            ans.push_back(L + 2);
            ans.push_back(L + 1);
            s[L] = 0;
            s[R - 1] = 1;
            R--;
            continue;
        }
    }
    reverse(ans.begin(), ans.end());
    if (ans.size() > n - 1) {
        cerr << tmp << "\n";
        assert(0);
    }
    // vector<int> a(n, 0);
    // for (int x : ans) {
    //     x--;
    //     int c = a[x];
    //     for (int i = x - 1; i >= 0; i--) {
    //         if (a[i] == c) {
    //             a[i] ^= 1;
    //             break;
    //         }
    //     }
    //     for (int i = x + 1; i < n; i++) {
    //         if (a[i] == c) {
    //             a[i] ^= 1;
    //             break;
    //         }
    //     }
    //     a[x] ^= 1;
    // }
    // for (int i = 0; i < n; i++) {
    //     if (a[i] != tmp[i] - '0') {
    //         assert(0);
    //     }
    // }
    cout << ans.size() << "\n";
    for (int x : ans) cout << x << " ";
    cout << "\n";
}
int main() {
    ios::sync_with_stdio(false), cin.tie(0);
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);
    int T;
    cin >> T;
    while (T--) solve();
}