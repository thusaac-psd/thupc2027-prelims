#include<bits/stdc++.h>
using namespace std;

void solve() {
    string A,B;
    cin >> A >> B;
    int zimuA[26] = {0},zimuB[26] = {0};
    for (char c : A) {
        zimuA[c - 'a']++;
    }
    for (char c : B) {
        zimuB[c - 'a']++;
    }
    int ok = 1;
    for (int i = 0;i < 26;i++) {
        if (zimuA[i]%2 != zimuB[i]%2) {
            ok = 0;
            break;
        }
    }
    cout<<ok;
}

int main(){
    ios::sync_with_stdio(false);
	cin.tie(nullptr);
    int T;
    cin >> T;
    for (int i = 0; i < T; i++)
    {
        solve();
    }
    return 0;
}