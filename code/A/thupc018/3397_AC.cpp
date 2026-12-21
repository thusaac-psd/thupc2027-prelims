#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ui unsigned int
#define ull unsigned long long
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
const int N=1e6+5;
int T;
int n,m;
char a[N],b[N];
int cnt[200],ct[200];
int solve(){
  rep(i,'a','z') cnt[i]=ct[i]=0;
  rep(i,1,n) ++cnt[a[i]];
  rep(i,1,m) ++ct[b[i]];
  rep(i,'a','z') if((cnt[i]^ct[i])&1) return 0;
  return 1;
}
int main(){
  ios::sync_with_stdio(0);
  cin.tie(0),cout.tie(0);
  cin>>T;
  while(T--){
    cin>>(a+1)>>(b+1);
    n=strlen(a+1),m=strlen(b+1);
    cout<<solve();
  }
  return 0;
}