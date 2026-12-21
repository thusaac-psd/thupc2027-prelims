#include<bits/stdc++.h>
using namespace std;
int n,k,m;string s;
signed main(){
ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
cin>>n,k=(n+1)>>1;
cout<<k<<'\n';
for(int i=1;i<=k;++i){
cout<<i<<' '<<i+k-1<<'\n';
}cout.flush();
cin>>s,s=' '+s;
if(s[0]=='1'){
for(int i=1;i<=k;++i){
if(s[i]=='0') break;
++m;
}cout<<m;cout.flush();
}else{
for(int i=1;i<=k;++i){
if(s[i]=='1') break;
++m;
}cout<<m+k;cout.flush();
}return 0;
}
