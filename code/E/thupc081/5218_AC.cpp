#include<bits/stdc++.h>
#define ll long long
#define int long long
#define pb push_back
#define fi first
#define se second
#define pii pair<int,int>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define tiiii tuple<int,int,int,int>
using namespace std;
int n;
string s;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n;
    int len=n/2;
    int m=(n+1)/2;
    cout<<m<<"\n";
    cout.flush();
    for(int i=1;i<=m;i++){
        cout<<i<<" "<<i+len-1<<"\n";
        cout.flush();
    }
    cin>>s;
    if(s[0]=='1'){
        int ans=0;
        for(int i=0;i<m;i++){
            if(s[i]=='1'){
                ans=i+1;
            }
        }
        cout<<ans<<"\n";
    }else{
        int ans=n;
        for(int i=0;i<m;i++){
            if(s[i]=='1'){
                ans=i+len-1+1;
                break;
            }
        }
        cout<<ans<<"\n";
    }
}