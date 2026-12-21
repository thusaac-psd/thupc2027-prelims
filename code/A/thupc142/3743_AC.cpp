#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
int n,m;
char a[N],b[N];
int c[30];
void solve(){
    cin>>(a+1)>>(b+1);
    n=strlen(a+1),m=strlen(b+1);
    for(int i=0;i<26;i++)c[i]=0;
    for(int i=1;i<=n;i++)++c[a[i]-'a'];
    for(int i=1;i<=m;i++)--c[b[i]-'a'];
    for(int i=0;i<26;i++){
        if(c[i]&1){
            cout<<"0";
            return;
        }
    }
    cout<<"1";
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}