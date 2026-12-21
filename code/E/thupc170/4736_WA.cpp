#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,m,t[100005],len;
string s;
int main(){
	cin>>n;
	if(n%2==0){
		m=n/2;
		cout<<m<<endl;
		for(int i=1;i<m;i++)cout<<i*2-1<<' '<<i*2+1<<endl;
		cout<<2<<' '<<n-2<<endl;
		cin>>s;
		s=" "+s;
		s[m]=(s[m]=='1'?'0':'1');
//		cout<<s<<'\n';
		for(int i=1;i<=m;i++)
			if(s[i]=='1')t[++len]=i;
		if(len==1){
			cout<<t[1]*2<<endl;
		}
		else{
			if(t[1]==1&&t[2]==m)cout<<1<<endl;
			else cout<<t[1]*2+1<<endl;
		}
	}
	else{
		m=n/2+1;
		cout<<m<<endl;
		for(int i=1;i<m;i++)cout<<i*2-1<<' '<<i*2+1<<endl;
		cout<<2<<' '<<n-1<<'\n';
		cin>>s;
		s=" "+s;
		s[m]=(s[m]=='1'?'0':'1');
		for(int i=1;i<=m;i++)
			if(s[i]=='1')t[++len]=i;
		if(len==1){
			cout<<t[1]*2<<endl;
		}
		else{
			if(t[1]==1&&t[2]==m)cout<<1<<endl;
			else cout<<t[1]*2+1<<endl;
		}
	}
	return 0;
}