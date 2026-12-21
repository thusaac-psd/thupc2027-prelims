#include <bits/stdc++.h>
using namespace std;
const int N=2e5+5;
#define ll long long
#define int long long
#define lll __int128
#define For(i,a,b) for(int i=(a);i<=(b);i++)
#define pb push_back
int n,m;
vector<int> g[N];
bool op[N];
void dfs(int u)
{
	if(op[u]) return;
	op[u]=1;
	for(int v:g[u]) dfs(v);
}
int n;
char ch[N];
int a[N];
void work()
{
	
}
signed main()
{
	
	n=5;
	m=(1<<n)-1;
	For(k,0,m)
	{
		For(i,1,n)
		{
			int t=k;
			For(j,i+1,n) if(t>>j-1&1^t>>i-1^1)
			{
				t^=1<<j-1;
				break;
			}
			int yes=0;
			for(int j=i-1;j>=1;j--) if(t>>j-1&1^t>>i-1^1)
			{
				yes=1;
				t^=1<<j-1;
				break;
			}
			if(!yes) continue;
			t^=1<<i-1;
			g[k].pb(t);
		}
	}
	dfs(0);
	For(k,0,m) if(!op[k])
	{
		For(i,1,n) cout<<(k>>i-1&1);
		puts("");
	}
	return 0;
}aa