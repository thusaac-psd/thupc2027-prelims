#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t;
    cin>>t;
    while(t--) {
        string a,b;
        cin>>a>>b;
        vector<int> A(26),B(26);
        for(auto i:a) A[i-'a']^=1;
        for(auto i:b) B[i-'a']^=1;
        cout<<(A==B);
    }
}