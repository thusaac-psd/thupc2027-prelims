#include<bits/stdc++.h>
using namespace std;

int main()
{
	int n;
	cin>>n;
	int l=0,r=n+1;
	while(l+1<r)
	{
		int mid=(l+r)/2;
		cout<<1<<endl;
		cout<<l<<" "<<mid<<endl;
		int x;
		cin>>x;
		if(x==0)
		{
			l=mid;
		}
		else
		{
			r=mid;
		}
	}
	cout<<r<<endl;
	return 0;
 } 
