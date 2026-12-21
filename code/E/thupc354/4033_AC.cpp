#include<bits/stdc++.h>
#define int long long 
using namespace std;
int n,m,p;
string s;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i+1<<' '<<min(n,m+i)<<endl;
	}
	cin>>s;
	if(s[0]=='1'){
		p=0;
		while(p<m&&s[p]=='1'){
			p++;
		}
		p++;
	}
	else{
		p=0;
		while(p<m&&s[p]=='0'){
			p++;
		}
		if(p==m){
			p=1;
		}
		else{
			p+=m+1;
		}
	}
	cout<<p<<endl;
}