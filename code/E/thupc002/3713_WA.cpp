#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=(1<<20)+100;
int n;string s;
main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<" "<<i+(n-1)/2<<endl;
	}
	cin>>s;int l=s.length();
	int cnt1=0,cnt2=0,cnt=0;
	for(int i=0;i<l;i++){
		cnt+=(s[i]=='1');
		if(i&&s[i]=='1'&&s[i-1]=='0')cnt1=i;
		if(i&&s[i]=='0'&&s[i-1]=='1')cnt2=i;
	}
	if(!cnt)cout<<8<<endl;
	else if(cnt==l)cout<<(n+1)/2<<endl;
	else if(cnt2)cout<<cnt2<<endl;
	else cout<<cnt1+(n+1)/2<<endl;
} 