#include<bits/stdc++.h>
using namespace std;

string solve(string s) {
    vector<char> st;
    for (char c : s) {
        st.push_back(c);
        while (st.size() >= 3) {
            int len = st.size();
            if (st[len - 3] == st[len - 1]) {
                st.pop_back();
                st.pop_back();
                st.pop_back();
            } else {
                break;
            }
        }
    }
    string res;
    for (char ch : st) 
    {
        res += ch;
    }
    return res;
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
        if (solve(A) == solve(B)) {
            ans += '1';
        } else {
            ans += '0';
        }
    }
    cout <<ans <<endl;
    return 0;
}
