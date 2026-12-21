#include<bits/stdc++.h>
using namespace std;
long long i,n,a;
string s;
int main()
{
	cin>>n;
	cout<<(n+1)/2<<"\n";
	for(i=1;i<=(n+1)/2;i=i+1)
	{
		cout<<i<<" "<<i+(n-1)/2;
		if(i<(n+1)/2)cout<<"\n";
	}
	cout<<endl;cin>>s;
	for(i=0;i<(n+1)/2;i=i+1)a=a+s[i]-48;
	if(s[0]==49)cout<<a<<endl;else cout<<(n+1)/2*2-a<<endl;
	return 0;
}