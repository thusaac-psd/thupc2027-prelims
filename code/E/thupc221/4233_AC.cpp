#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    //cin.tie(0)->sync_with_stdio(0);
    ll n;
    cin >> n;
    ll m=(n+1)/2;
    cout << m << '\n';
    vector<pair<int,int>> q;
    for(int i=1;i<=m;i++){
        cout << i << ' ' << i+m-1 << '\n';
        q.emplace_back(i,i+m-1);
    }
    cout.flush();
    string s;
    cin >> s;
    int l=1,r=n;
    for(int i=0;i<m;i++){
        if(s[i]=='0'){
            l=max(l,q[i].second+1);
            if(r!=n){
                r=min(r,q[i].first-1);
            }
        }
        else{
            l=max(l,q[i].first);
            r=min(r,q[i].second);
        }
    }
    cout << r << ' ';
    cout.flush();
}