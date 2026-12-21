#include<bits/stdc++.h>
#define maxn (1<<20)+10
#define ll long long
#define fup(i,l,r) for(int i=l;i<=r;i++)
#define fdn(i,l,r) for(int i=r;i>=l;i--)
using namespace std; 

int n;
string a;

int main()
{
	int T; cin>>T;
	while(T--)
	{
		cin>>n; fflush(stdout);
		if(n==1)
		{
			puts("0");
			fflush(stdout);
		}
		else
		{
			cout<<(n+1)/2<<endl;
			fflush(stdout);
			int k=(n+1)/2;
			for(int i=1;i<=k;i++)
			{
				printf("%d %d\n",i,i+k-1);
				fflush(stdout);
			}
			cin>>a;
			fflush(stdout);
			
			int L=-1,R=-1;
			for(int i=1;i<=k;i++)
			{
				int c=a[i-1]-'0';
				if(c==1 && L==-1) L=i;
				if(c==0 && R==-1) R=i-1;
			}
			if(R==-1) R=k;
			
			if(L==-1)
			{
				cout<<2*k<<endl;
				fflush(stdout);
			}
			else if(L==1)
			{
				cout<<R<<endl;
				fflush(stdout);
			}
			else
			{
				cout<<L+k-1<<endl;
				fflush(stdout); 
			}
		}
	}
	return 0;
}