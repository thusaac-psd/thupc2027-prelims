#include <iostream>
#include <algorithm>
#include <cstdio>
#include <set>
#include <vector>
using namespace std;
typedef long long ll;
#define N 200005

int n;
string s, t;

void solve() {
    cin >> n >> s;
    s = ' ' + s;
    t = " ";
    set<int> st, st0, st1;
    for (int i = 1; i <= n; i++) t = t + '0', st0.insert(i);
    for (int i = 1; i <= n; i++)
        if (s[i] == '1') st.insert(i);
    vector<int> ans;
    while (ans.size() < n && st.size()) {
        // cout << st.size() << '\n';
        // for (int i : st) cout << i << ' ';
        // cout << '\n';
        int i = *st.begin();
        if (t[i] == '0') {
            auto j = st0.upper_bound(i);
            if (j == st0.end()) {
                cout << -1 << '\n';
                return ;
            }
            auto l = j, r = j; l--; r++;
            st1.insert(*l); st1.insert(*j);
            if (r != st0.end()) st1.insert(*r);
            ans.push_back(*j);
            t[i] = '1';
            st.erase(i);
            t[*j] = '1';
            if (t[*j] != s[*j]) st.insert(*j);
            else st.erase(*j);
            if (r != st0.end()) {
                t[*r] = '1';
                if (t[*r] != s[*r]) st.insert(*r);
                else st.erase(*r);
            }
            st0.erase(l); st0.erase(j);
            if (r != st0.end()) st0.erase(r);
        } else {
            auto j = st1.upper_bound(i);
            if (j == st1.end()) {
                cout << -1 << '\n';
                return ;
            }
            auto l = j, r = j; l--; r++;
            st0.insert(*l); st0.insert(*j);
            if (r != st1.end()) st0.insert(*r);
            ans.push_back(*j);
            t[i] = '0';
            st.erase(i);
            t[*j] = '0';
            if (t[*j] != s[*j]) st.insert(*j);
            else st.erase(*j);
            if (r != st1.end()) {
                t[*r] = '0';
                if (t[*r] != s[*r]) st.insert(*r);
                else st.erase(*r);
            }
            st1.erase(l); st1.erase(j);
            if (r != st1.end()) st1.erase(r);
        }
        // if (st0.find(i+1) != st0.end()) { /* s[i+1]是0 */
        //     auto j = st0.lower_bound(i+1);
        //     auto l = j, r = j; l--; r++;
        //     st1.insert(*l); st1.insert(*j); st1.insert(*r);
        //     ans.push_back(*j);
        //     st0.erase(l); st0.erase(j); st0.erase(r);
        // } else {
        //     auto j = st1.lower_bound(i+1);
        //     auto l = j, r = j; l--; r++;
        //     st0.insert(*l); st0.insert(*j); st0.insert(*r);
        //     ans.push_back(*j);
        //     st1.erase(l); st1.erase(j); st1.erase(r);
        // }
    }
    if (ans.size() >= n) {
        cout << -1 << '\n';
    } else {
        cout << ans.size() << '\n';
        for (int i : ans) cout << i << ' ';
        cout << '\n';
    }
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}

/*
1 1 1 1 1 1
2 2 2 -> 6
3 3 -> 6
3 3 + 3 -> 9
2 2 2 + 2 -> 
*/