//Author: Kevin
#include<bits/stdc++.h>
//#pragma GCC optimize("O2")
using namespace std;
#define pb emplace_back
#define mp make_pair
#define ALL(x) (x).begin(),(x).end()
#define rALL(x) (x).rbegin(),(x).rend()
#define srt(x) sort(ALL(x))
#define rev(x) reverse(ALL(x))
#define rsrt(x) sort(rALL(x))
#define sz(x) (int)(x.size())
#define inf 0x3f3f3f3f
#define lb(v,x) (int)(lower_bound(ALL(v),x)-v.begin())
#define ub(v,x) (int)(upper_bound(ALL(v),x)-v.begin())
#define uni(v) v.resize(unique(ALL(v))-v.begin())
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
using i128=__int128_t;
void die(string S){puts(S.c_str());exit(0);}
int n;
int p[4004000];
int cnt[4004000];
int value[4004000];
int ps[4004000];
int tmp[32][4004000];
void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>p[i];
	int ans=0;
	for(int i=1;i<=n;i++) ans+=(ps[i]=(p[i]==i));
	for(int i=1;i<=n;i++) ps[i]+=ps[i-1];
	for(int i=2;(1<<i)<=n;i++)
	{
		// memset(cnt,0,sizeof(int)*(n+2));
		const int h=(i+1)/2;
		const int b=h/2;
		for(int a=0;a<(1<<b);a++) memset(tmp[a],0,sizeof(int)*(n+2));
		for(int j=0;j<(1<<h);j++)
		{
			value[j]=0;
			for(int x=0;x<h;x++)
				if(j>>x&1)
				{
					value[j]+=(1<<x);
					if(x!=i-x-1) value[j]+=(1<<i-x-1);
				}
		}
		for(int j=1;j<=n;j++)
		{
			int msk=0;
			int val=j;
			int diff=p[j]-j;
			for(int v=0;v<h;v++)
				if(abs(diff)>>v&1)
				{
					if(v*2+1==i) continue;
					if(diff<0)
					{
						diff+=(1<<(i-v-1))-(1<<v);
						val-=(1<<(i-v-1));
					}
					else
					{
						diff-=(1<<(i-v-1))-(1<<v);
						val-=(1<<v);
					}
				}
				else
					msk|=(1<<v);
			if(!diff)
			{
				int msk2=msk&((1<<h)-(1<<b));
				for(int r=msk2;;r=(r-1)&msk2)
				{
					int dest=val-value[r];
					if(dest>=1&&dest+(1<<i)-1<=n)
						tmp[msk&((1<<b)-1)][dest]++;
					if(!r) break;
				}
			}
		}
		for(int a=(1<<b)-1;a;a--)
		{
			int lbt=(a&(-a));
			for(int j=1;j+(1<<i)-1<=n;j++)
			{
				tmp[a^lbt][j]+=tmp[a][j];
				if(j>value[lbt]) tmp[a^lbt][j-value[lbt]]+=tmp[a][j];
			}
		}
		for(int j=1;j+(1<<i)-1<=n;j++)
			ans=max(ans,tmp[0][j]+ps[j-1]+ps[n]-ps[j+(1<<i)-1]);
	}
	cout<<ans<<'\n';
}
int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--)
		solve();
	return 0;
}