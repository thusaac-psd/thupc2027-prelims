#include<bits/stdc++.h>
namespace LMY{
	template<typename P,typename Q>
	P max(P x,Q y){return x<y?y:x;}
	template<typename P,typename Q>
	P min(P x,Q y){return x>y?y:x;}
	using std::pair;
	#define int long long
	#define pii pair<int,int>
	#define ppi pair<pii,int>
	#define pip pair<int,pii>
	#define ppp pair<pii,pii>
	#define lp first
	#define rp second
	#define edl putchar('\n')
	#define lowbit(x) ((x)&(-(x)))
	constexpr int inf=0x3f3f3f3f3f3f3f3f;
	int read()
	{
		int f=1,x=0;char ch=getchar();
		while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
		while('0'<=ch&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar();}
		return x*f;
	}
	void write(int x)
	{
		if(x<0) putchar('-'),x=-x;
		if(x>9) write(x/10);
		putchar(x%10+'0');
	}
	void print(int x,char ed='\n'){write(x);putchar(ed);}
	constexpr int N=2*1e5+100,P=1e9+7;
	int gcd(int a,int b){return (!a||!b)?(a|b):gcd(b,a%b);}
	int n,a[N],a2[N],a3[N],sum,base;
	int stk[N],top;
	std::vector<int> id[100];
	std::vector<ppp> ans;
	void solve()
	{
		n=read();sum=0;
		for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i];
		base=sum;
		int s2=0,s3=0;
		while(base%2==0) base/=2,s2++;
		while(base%3==0) base/=3,s3++;
		sum/=base;
		for(int i=0;i<=s2;i++) id[i].clear();
		for(int i=1;i<=n;i++)
		{
			if(a[i]%base!=0){printf("No\n");return ;}
			a[i]/=base;if(sum%a[i]!=0){printf("No\n");return ;}
			a2[i]=0,a3[i]=0;
			while(a[i]%2==0) a[i]/=2,a2[i]++;
			while(a[i]%3==0) a[i]/=3,a3[i]++;
			id[a2[i]].push_back(i);
		}
		ans.clear();
		for(int i=0;i<=s2;i++)
		{
			if(!id[i].size()) continue;
			std::sort(id[i].begin(),id[i].end(),[](int x,int y){return a3[x]>a3[y];});
			top=0;
			for(int x:id[i])
			{
				stk[++top]=x;
				while(1)
				{
					if(top==2&&a3[stk[top]]==a3[stk[top-1]]&&i!=s2)
					{
						ans.push_back({{2,0},{stk[top],stk[top-1]}});
						int y=min(stk[top],stk[top-1]);
						top-=2;a2[y]++;id[i+1].push_back(y);
					}
					else if(top>=3&&a3[stk[top]]==a3[stk[top-1]]&&a3[stk[top]]==a3[stk[top-2]])
					{
						ans.push_back({{3,stk[top]},{stk[top-1],stk[top-2]}});
						int y=min(stk[top],min(stk[top-1],stk[top-2]));
						top-=3;a3[y]++;stk[++top]=y;
					}
					else break;
				}
			}
			if(top==1&&i==s2) continue;
			if(top){printf("No\n");return ;}
		}
		printf("Yes\n");
		print(ans.size());
		for(ppp x:ans)
		{
			print(x.lp.lp,' ');
			if(x.lp.lp==2) print(x.rp.lp,' '),print(x.rp.rp);
			else print(x.lp.rp,' '),print(x.rp.lp,' '),print(x.rp.rp);
		}
	}
	signed Main()
	{
		for(int T=read();T--;) solve();
		return 0;
	}
}
signed main()
{
//	system("fc 0.out 0.ans");
//	freopen("0.in","r",stdin);
//	freopen("0.out","w",stdout);
	return LMY::Main();
}
/*
(x,y)+(x,y) -> (x+1,y)
(x,y)+(x,y)+(x,y) -> (x,y+1)
*/




