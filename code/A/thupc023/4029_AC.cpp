#include<bits/stdc++.h>
#define ll long long
#define tm wsnl
using namespace std;
const int N=200;
const int M=998244353;
int n,a[N];
void solve(){
	string s,t;
	cin>>s>>t;
	memset(a,0,sizeof(a));
	for(int i=0;i<s.size();i++)a[s[i]]^=1;
	for(int i=0;i<t.size();i++)a[t[i]]^=1;
	bool flag=1;
	for(int i='a';i<='z';i++){
		if(a[i])flag=0;
	}
	cout<<flag;
}
int main(){
	//freopen("machine.in","r",stdin);
	//freopen("machine.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;cin>>T;
	while(T--)solve();
	return 0;
}
