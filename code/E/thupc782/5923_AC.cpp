#include<bits/stdc++.h>
using namespace std;
#define N 100005
int n,m,len,l[N],r[N],s,pos;
int main()
{
	cin.tie(0)->sync_with_stdio(0);
	cin>>n;
	len=n>>1;
	int m=n-len;
	cout<<m<<'\n';
	for(int i=1;i<=m;i++)
	{
		l[i]=i;r[i]=i+len-1;
		cout<<l[i]<<' '<<r[i]<<'\n';
	}
	cout.flush();
	for(int i=1;i<=m;i++)
	{
		char w;
		cin>>w;
		if(w=='1')
		{
			s++;
			if(!pos) pos=i;
		}
	}
	if(!pos) cout<<n;
	else if(pos==1) cout<<s;
	else cout<<n-s;
	return 0;
}