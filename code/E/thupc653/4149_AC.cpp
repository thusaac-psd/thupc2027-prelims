#include<bits/stdc++.h>
using namespace std;
string s;
int n,m,i,p,k;
int main()
{
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(i=1;i<=m;i++)
		cout<<i<<" "<<i+m-1<<endl<<flush;
	cin>>s;
	for(auto x:s)
		if(x=='1')k++;
	if(s[0]=='1')p=k;
	else p=2*m-k;
	cout<<p<<endl<<flush;
} 