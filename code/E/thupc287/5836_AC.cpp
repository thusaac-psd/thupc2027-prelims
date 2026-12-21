#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
int n,m,st,tot,pos;
string s;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>n;m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++)
		cout<<max(1ll,2*i-2)<<' '<<min(n-1,2*i)<<endl;
	cin>>s;
	for(int i=0;i<m;i++){
		if(s[i]=='1'){
			if(!tot) st=i;
			tot++;
		}
	}
	if(!tot) pos=n;
	else if(tot==1) pos=2*(st+1)-1;
	else pos=2*(st+1);
	cout<<pos<<endl;
	return 0;
}