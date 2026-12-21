#include<bits/stdc++.h>
// #pragma GCC optimize("Ofast")
// #pragma GCC optimize("unroll-loops")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,tune=native")
using namespace std;
#define int long long
inline int read(){
   int s=0,w=1;
   char ch=getchar();
   while(ch<'0'||ch>'9'){if(ch=='-')w=-1;ch=getchar();}
   while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
   return s*w;
}
const int p=998244353;
int qp(int x,int y)
{
	int res=1;
	for(int t=x; y; y>>=1,t=1ll*t*t%p)
		if(y&1) res=1ll*res*t%p;
	return res;
}

struct Node {
	int id, pos, l;
} stk[N];
int top;
signed main()
{
	for(int T=read();T--;)
	{
		string s[N];
		for(int i = 1; i<=n;++i) cin >> s[i];
		sort(s+1,s+n+1);
		stk[++top] = (Node){0,0,0};
		stk[++top] = (Node){1,1,(int)s[1].length()};
		
		for(int i = 2;i<=n;++i) {
			int lcp = 0;
			while(s[i][lcp] == s[i-1][lcp]) lcp++;
			while(top > 1 && stk[top]) {
				link();
			}
		}
	}
	return 0;
}ce