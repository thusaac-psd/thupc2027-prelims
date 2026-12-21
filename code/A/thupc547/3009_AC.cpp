#include<bits/stdc++.h>
using namespace std;
const int N=26;
int tst,n,m,t[N],s;string x,y;
int main()
{
	std::ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>tst;
	while(tst--)
	{
		cin>>x>>y,n=x.size(),m=y.size();
		for(int i=0;i<N;++i)t[i]=0;
		for(int i=0;i<n;++i)t[x[i]-'a']^=1;
		for(int i=0;i<m;++i)t[y[i]-'a']^=1;
		s=0;
		for(int i=0;i<N;++i)s|=t[i];
		cout<<(!s);
	}
	return 0;
}