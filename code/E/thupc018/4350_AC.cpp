#include<bits/stdc++.h>
using namespace std;
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
const int N=1e5+5;
int n;
char res[N];
int a[N];
int main(){
  cin>>n;
  int m=(n+1)/2;
  cout<<m<<endl;
  rep(i,1,m) cout<<i<<' '<<i+m-1<<endl;
  rep(i,1,m) cin>>res[i];
  rep(i,1,m){
    int l=i,r=i+m-1;
    if(res[i]=='1') ++a[l],--a[r+1];
    else ++a[1],--a[l],++a[r+1];
  }
  rep(i,1,n) a[i]+=a[i-1];
  rep(i,1,n) if(a[i]==m) cout<<i<<endl;
  return 0;
}