#include<bits/stdc++.h>
using namespace std;
int n,m,o,l,r;
string s;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie();
	cin>>n;
	m=(n+1)/2;
	cout<<m<<"\n";
	for(int i=1;i<=m;i++)
	{
		l=i;
		r=i+m-1;
		cout<<l<<" "<<r<<endl;
		cout.flush(); 
	}
	cin>>s;
	l=m;
	r=-1;
	for(int i=0;i<m;i++)
	{
		if(s[i]=='1')
		{
			l=min(l,i+1);
			r=max(r,i+1);
		}
	}
	if(r==-1)o=2*m;
	else
	{
		if(l==1&&r==m)o=m;
		else if(r<m)o=r;
		else o=m+l-1;
	 } 
	cout<<o<<"\n";
	cout.flush();
 } 