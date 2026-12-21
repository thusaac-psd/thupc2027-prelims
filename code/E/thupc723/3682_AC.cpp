#include<bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define ll long long
using namespace std;
int n,m,k,p,i,l,r;
string s;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>n;
    m=(n+1)/2;
    cout<<m<<'\n';
    for(i=1;i<=m;i++){
        l=i+1;
        r=min(n,m+i);
        cout<<l<<' '<<r<<'\n';
    }
    cout.flush();
    cin>>s;
    k=0;
    for(i=0;i<m;i++){
        if(s[i]=='1')k++;
    }
    if(k==0)p=1;
    else if(s[0]=='1')p=k+1;
    else p=2*m-k+1;
    cout<<p<<'\n';
    cout.flush();
    return 0;
}