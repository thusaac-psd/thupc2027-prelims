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
char a[1000010], b[1000010], c[26];
signed main() {
    ios::sync_with_stdio(0);
    int T;
    cin >> T;
    for (int I = 1; I <= T; I++) {
        cin >> cins(a + 1) >> cins(b + 1);
        int x = strlen(a + 1), y = strlen(b + 1);
        for (int i = 0; i < 26; i++)c[i] = 0;
        for (int i = 1; i <= x; i++)c[a[i] - 'a'] ^= 1;
        for (int i = 1; i <= y; i++)c[b[i] - 'a'] ^= 1;
        int ok = 1;
        for (int i = 0; i < 26; i++)if (c[i])ok = 0;
        cout << ok;
    }
    cout << endl;
    return 0;
}