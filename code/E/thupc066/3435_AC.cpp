#include<bits/stdc++.h>
using namespace std;
int n,st,ed;
string s;
int main(){
	cin>>n;
	if(n&1)n++;
	cout<<n/2<<endl;
	for(int i=1;i<=n/2;i++)cout<<i<<" "<<i+n/2-1<<endl;
	cin>>s;s=" "+s;
	for(int i=1;i<=n/2;i++)if(s[i]=='1')ed=i;
	for(int i=n/2;i>=1;i--)if(s[i]=='1')st=i;
	if(!st)cout<<n<<endl;
	else if(ed<n/2)cout<<ed<<endl;
	else cout<<st+n/2-1<<endl;
}