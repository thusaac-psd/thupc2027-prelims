#include<bits/stdc++.h>
using namespace std;
int n;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	int m=(n+1)>>1;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+m-1<<endl;
	}
	string s;
	cin>>s;
	int cnt=0;
	for(auto i:s)cnt+=(i=='1');
	if(s[0]=='1')cout<<cnt<<endl;
	else cout<<m*2-cnt<<endl;
	return 0;
}