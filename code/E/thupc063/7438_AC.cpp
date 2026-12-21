#include<iostream>
#include<algorithm>
#include<cstdio>
#include<string>
#include<vector>
#define PII pair<int,int>
#define int long long
#define N 100005
using namespace std;
int n,nn,m;
string s;
signed main(){
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>nn;
	m=(nn+1)/2;
	cout<<m<<'\n';
	cout.flush();
	n=nn;
	if(nn%2)
		n--;
	for(int i=1;i<=m;i++)
		cout<<i<<' '<<i+m-1<<'\n',cout.flush();
	cin>>s;
	int cnt1=0,cnt0=0;
	for(int i=0;i<s.size();i++){
		if(s[i]=='1')
			cnt1++;
		else
			break;
	}
	for(int i=0;i<s.size();i++){
		if(s[i]=='0')
			cnt0++;
		else
			break;
	}
	if(cnt1)
		cout<<cnt1,cout.flush();
	else
		cout<<m+cnt0,cout.flush();
	return 0;
}