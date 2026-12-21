#include <iostream>
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>
#include <stdlib.h>
#include <time.h>
#include <map>
#include <complex>
#include <math.h>
#include <stack>
#include <unordered_map>
#include <set>
#include <string>
#include <iomanip>
#include <bitset>
#include <random>
#include <array>
#ifdef _MSC_VER
#include <__msvc_int128.hpp>
#define __int128 _Signed128
#endif
using namespace std;
#define int long long
#define Q make_pair
#define A first
#define B second
typedef pair<int, int> pii;
#define P 998244353ll
//#define P 1000000007ll
#define j0 j0_
#define j1 j1_
#define jn jn_
#define y0 y0_
#define y1 y1_
#define yn yn_
#define tm tm_
#define cins(x) (*(char(*)[2147483647])(x))
/*int n, ok[131072], fr[131072], fs[131072];
void bfs(int i) {
    queue<int> q;
    q.push(i);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        for (int h = 0; h < n; h++) {
            int k = i;
            if ((k >> h) & 1) {
                k -= (1ll << h);
                for (int j = h - 1; j >= 0; j--)if ((k >> j) & 1) { k -= (1ll << j); break; }
                for (int j = h + 1; j < n; j++)if ((k >> j) & 1) { k -= (1ll << j); break; }
            }
            else {
                k += (1ll << h);
                for (int j = h - 1; j >= 0; j--)if (((k >> j) & 1) == 0) { k += (1ll << j); break; }
                for (int j = h + 1; j < n; j++)if (((k >> j) & 1) == 0) { k += (1ll << j); break; }
            }
            if (ok[k] == -1)ok[k] = ok[i] + 1, fr[k] = i, fs[k] = h, q.push(k);
        }
    }
}
int chk(int i) {
    if (n == 1)return 1;
    if ((i & 1) == ((i >> 1) & 1))return 1;
    if (((i >> (n - 1)) & 1) == (((i >> (n - 2)) & 1)))return 1;
    for (int j = 1; j < n - 1; j++)if (((i >> (j - 1)) & 1) == (((i >> j) & 1)) && (((i >> j)) & 1) == (((i >> (j + 1)) & 1)))return 1;
    return 0;
}*/
int n;
char s[300010];
vector<int> v;
signed main() {
    ios::sync_with_stdio(0);
    /*cin >> n;
    memset(ok, -1, sizeof(ok));
    ok[0] = 0;
    bfs(0);
    for (int i = 0; i < (1ll << n); i++)cout << i << "\t" << ok[i] << "\t" << chk(i) << endl;*/
    int T;
    cin >> T;
    for (int I = 1; I <= T; I++) {
        cin >> n >> cins(s + 1);
        s[0] = s[1], s[n + 1] = s[n];
        int kl = 0;
        for (int i = 1; i <= n; i++)if (s[i] == s[i - 1] && s[i] == s[i + 1])kl = i;
        for (int i = 2; i <= n - 1; i++)if (s[i] == s[i - 1] && s[i] == s[i + 1])kl = i;
        if (!kl)cout << -1 << endl;
        else {
            v.clear();
            kl--;
            int kr = kl + 2;
            if (s[kl + 1] == '1')v.push_back(kl + 1), s[kl] = s[kl + 1] = s[kl + 2] = '0';
            if (kl == 0)kl = 1;
            if (kr == n + 1)kr = n;
            while (kl > 1 || kr < n) {
                s[0] = s[1], s[n + 1] = s[n];
                while (kl > 1 && s[kl - 1] == '0')kl--;
                while (kr < n && s[kr + 1] == '0')kr++;
                if (kl == 1 && kr == n)break;
                int rl = kl - 1, rr = kr + 1, tl = 0, tr = 0;
                while (rl > 0 && s[rl - 1] == '1')rl--;
                while (rr < n + 1 && s[rr + 1] == '1')rr++;
                if (rl == 0)tl = 1, rl = 1;
                if (rr == n + 1)tr = 1, rr = n;
                if (rl <= kl - 3) {
                    v.push_back(kl - 2), s[kl - 1] = s[kl - 2] = s[kl - 3] = '0'; continue;
                }
                else if (rr >= kr + 3) {
                    v.push_back(kr + 2), s[kr + 1] = s[kr + 2] = s[kr + 3] = '0'; continue;
                }
                else if (kl == 1) {
                    if (rr == kr + 1) {
                        v.push_back(kr - 1), v.push_back(kr), s[kr + 1] = '0';
                        continue;
                    }
                    if (kr - kl == 1) {
                        v.push_back(kl), s[kl] = s[kl + 1] = s[kr] = '1';
                        v.push_back(kl), s[kl] = s[kl + 1] = '0';
                        v.push_back(kr + 1), s[kr] = s[kr + 1] = s[kr + 2] = '0';
                        continue;
                    }
                    v.push_back(kl + 1), s[kl] = s[kl + 1] = s[kr] = '1';
                    v.push_back(kl), s[kl] = s[kl + 1] = '0';
                    v.push_back(kr + 1), s[kr] = s[kr + 1] = s[kr + 2] = '0';
                    continue;
                }
                else if (kr == n) {
                    if (rl == kl - 1) {
                        v.push_back(kl + 1), v.push_back(kl), s[kl - 1] = '0';
                        continue;
                    }
                    if (kr - kl == 1) {
                        v.push_back(kr), s[kl] = s[kr - 1] = s[kr] = '1';
                        v.push_back(kr), s[kr - 1] = s[kr] = '0';
                        v.push_back(kl - 1), s[kl] = s[kl - 1] = s[kl - 2] = '0';
                        continue;
                    }
                    v.push_back(kr - 1), s[kl] = s[kr - 1] = s[kr] = '1';
                    v.push_back(kr), s[kr - 1] = s[kr] = '0';
                    v.push_back(kl - 1), s[kl] = s[kl - 1] = s[kl - 2] = '0';
                    continue;
                }
                if (tl == 1)rl = 0;
                if (tr == 1)rr = n + 1;
                if (rl <= kl - 2) {
                    v.push_back(kr - 1), s[kl] = s[kr - 1] = s[kr] = '1';
                    v.push_back(kl - 1), s[kl - 2] = s[kl - 1] = s[kl] = '0';
                    v.push_back(kr), s[kr - 1] = s[kr] = s[kr + 1] = '0';
                    continue;
                }
                else if (rr >= kr + 2) {
                    v.push_back(kl + 1), s[kl] = s[kl + 1] = s[kr] = '1';
                    v.push_back(kl), s[kl - 1] = s[kl] = s[kl + 1] = '0';
                    v.push_back(kr + 1), s[kr] = s[kr + 1] = s[kr + 2] = '0';
                    continue;
                }
                else {
                    v.push_back(kl + 1), s[kl] = s[kl + 1] = s[kr] = '1';
                    v.push_back(kl), s[kl - 1] = s[kl] = s[kl + 1] = '0';
                    kr--;
                    continue;
                }
            }
            cout << v.size() << endl;
            for (int i = v.size() - 1; i >= 0; i--)cout << v[i] << " "; cout << endl;
        }
    }
    return 0;
}