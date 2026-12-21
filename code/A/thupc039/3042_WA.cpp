#include <bits/stdc++.h>
using namespace std;

const int N = 1000000;

string a, b;
char stk[N + 10]; int top;
int cnt[27];

string solve(string s) {
    top = 0;
    for (int i = 0; i < s.size(); ++i) {char ch = s[i];
        if (top >= 2 && stk[top - 1] == ch) {stk[top - 1] = stk[top]; --top;}
        else stk[++top] = ch;
        while (top >= 2 && stk[top] == stk[top - 1]) top -= 2;
    }
    string res = ""; for (int i = 1; i <= top; ++i) res += stk[i]; return res;
}

void work() {
    cin >> a >> b; a = solve(a), b = solve(b);
    memset(cnt, 0, sizeof(cnt));
    for (int i = 0; i < a.size(); ++i) ++cnt[a[i] - 'a'];
    for (int i = 0; i < b.size(); ++i) --cnt[b[i] - 'a'];
    for (int i = 0; i < 26; ++i) if (cnt[i] != 0) {cout << 0; return;}
    cout << 1;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T; cin >> T; while (T--) work();
    return 0;
}