#include <bits/stdc++.h>
using namespace std;
int T;
string a,b;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--){
        cin>>a>>b;
        int ans=0;
        for(int i=0;i<a.size();i++){
            ans^=1<<(a[i]-'a');
        }
        for(int i=0;i<b.size();i++){
            ans^=1<<(b[i]-'a');
        }
        if(ans==0)cout<<1;
        else cout<<0;
    }
    return 0;
}