#include <bits/stdc++.h>
using namespace std;

string solve(string s) {
    vector<char> st;
    for (char c : s) {
        st.push_back(c);
        while (st.size() >= 3) {
            int n = st.size();
            if (st[n - 3] == st[n - 1]) {
                char mid = st[n - 2];
                st.pop_back();
                st.pop_back();
                st.pop_back();
                st.push_back(mid);
            } else {
                break;
            }
        }
    }
    return string(st.begin(), st.end());
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    string ans;
    while (T--) {
        string A, B;
        cin >> A >> B;
        if (solve(A) == solve(B))
        {
            ans += '1';
        } 
        else
        {
            ans += '0';
        } 
    }
    cout << ans <<endl;
    return 0;
}
