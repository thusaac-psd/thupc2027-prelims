#include <bits/stdc++.h>
using namespace std;
int n;  
int main()
{
	cin>>n;
	int sum=__builtin_popcount(n);
	int l=1,r=n;
	if(sum==1)cout<<__lg(n)<<"\n"; 
	else cout<<__lg(n)+1<<"\n";
	while(l<r)
	{
		int mid=l+r>>1;
		cout<<l<<" "<<mid<<"\n";
		char opt;
		cin>>opt;
		if(opt=='1')r=mid;
		else l=mid+1;
	}
	cout<<l<<"\n"; 
	return 0;
 } 