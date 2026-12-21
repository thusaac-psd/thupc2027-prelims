#include<iostream>
using namespace std;
int n,tot;
int main()
{
	cin>>n;
	n--;
	int md=(n+2)/2;
	cout<<md<<"\n";
	for(int i=1,j=n-md+1;i<=md,j<=n;i++,j++) cout<<i<<" "<<j<<"\n";
	cout.flush();
	string s;
	cin>>s;
	int cnt=0;
	for(auto i:s) cnt+=i-'0';
	if(s[0]=='1')
	{
		cout<<cnt<<"\n";
	}
	else
	{
		cout<<n+1-cnt<<"\n";
	}
	return 0;
}