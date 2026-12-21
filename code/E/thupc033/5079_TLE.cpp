#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl "\n"
#define il inline
int n,l[500005],r[500005]; 
string A;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	if(n<3)
	{
		cout<<1<<endl;
		cout<<"1 1";
		cout.flush();
		cin>>A;
		if(A[1]=='1')
		{
			cout<<1<<endl;
		}
		else cout<<2<<endl;
		return 0;
	}
	int m=1;
	int qwq=2;
	l[1]=1,r[1]=2;
	for(;qwq<=n;)
	{
		m++;
		if(qwq+2>=n)
		{
			l[m]=qwq,r[m]=n-1;
			break;
		}
		l[m]=qwq,r[m]=min(n,qwq+2);
		qwq+=2;
	}
	cout<<m<<endl;
	for(int i=1;i<=m;i++)
	{
		cout<<l[i]<<" "<<r[i]<<endl;
	}
	cout.flush();
	cin>>A;
	A=" "+A;
	for(int i=1;i<=m;i++)
	{
		if(A[i]=='1')
		{
			if(i!=m&&A[i+1]=='1')
			{
				cout<<r[i];
				cout.flush();
				return 0;
			}
			else if(A[i-1]!='1'&&A[i+1]!='1')
			{
				if(r[i]!=l[i]+1)
				{
					cout<<(r[i]+l[i])/2;
					cout.flush();
					return 0;
				}
				else
				{
					cout<<r[i];
					cout.flush();
					return 0;
					
				}
			}
		}
	}
	cout<<n;
	cout.flush();
	return 0;
}
//cout.flush();