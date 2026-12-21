#include<bits/stdc++.h>
#define F(i,a,b) for(int i=(a);i<=(b);i++)
#define R(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
int n,m,cnt;string s;
int main(){
	cin>>n,m=(n+1)/2,cout<<m<<endl;
	F(i,1,m) cout<<i<<' '<<i+m-1<<endl;cin>>s;
	F(i,1,m)if(s[i-1]=='1') cnt++;
	if(s[0]=='1') cout<<cnt<<endl;
	else cout<<(n%2==0?n-cnt:n+1-cnt)<<endl;
}