#include<bits/stdc++.h>
#define time(null) chrono::steady_clock::now().time_since_epoch().count()
#define int long long
#define uint unsigned long long
#define debug() cout<<"come here\n"
#define INF 0x3f3f3f3f3f3f3f3f
#define pii pair<int,int>
#define pb push_back
#define Code return
#define by 0
#define MCYYDS ;
using namespace std;
int qpow(int a,int b,int p=INF){int ret=1;while(b){if(b&1)ret=(ret*a)%p;a=(a*a)%p;b>>=1;}return ret;}
inline int read(){int ret=0,f=1;char ch=getchar();while(ch<'0'||ch>'9')f=(ch=='-'?-1:f),ch=getchar();while(ch>='0'&&ch<='9')ret=(ret<<3)+(ret<<1)+(ch^48),ch=getchar();return ret*f;}
inline void write(int x){if(x<0){putchar('-');write(-x);return ;}if(x>9)write(x/10);putchar((char)(x%10+48));}
inline void writech(int x,char ch){write(x);putchar(ch);}
map<int,vector<int> > mp;
priority_queue<int,vector<int>,greater<int> > q;
struct node{
	int op,a,b,c;
};
int a[200005];
signed main()
{
//	ios::sync_with_stdio(0);
//	cin.tie(0);
//	cout.tie(0);
	int T=read();
	while(T--)
	{
		int n=read(),sum=0;
		mp.clear();
		while(q.size())q.pop();
		for(int i=1;i<=n;i++)
		{
			a[i]=read();
			sum+=a[i];
			if(mp[a[i]].size()==0)q.push(a[i]);
			mp[a[i]].pb(i);
		}
		vector<node> ans;
		bool flag=1;
		while(q.size())
		{
			int u=q.top();
			q.pop();
			if(u==sum)break;
			if(mp[u].size()==1)
			{
				flag=0;
				break;
			}
			if(mp[u].size()%2==0)
			{
				for(int i=0;i<mp[u].size();i+=2)
				{
					int x=mp[u][i],y=mp[u][i+1];
					if(x>y)swap(x,y);
					ans.pb({2,x,y,0});
					mp[u*2].pb(x);
				}
			}
			else
			{
				for(int i=0;i<mp[u].size()-3;i+=2)
				{
					int x=mp[u][i],y=mp[u][i+1];
					if(x>y)swap(x,y);
					ans.pb({2,x,y,0});
					mp[u*2].pb(x);
				}
				int x=mp[u][mp[u].size()-3],y=mp[u][mp[u].size()-2],z=mp[u][mp[u].size()-1];
				if(x>y)swap(x,y);
				if(y>z)swap(y,z);
				if(x>y)swap(x,y);
				if(y>z)swap(y,z);
				ans.pb({3,x,y,z});
				mp[u*3].pb(x);
			}
		}
		if(!flag)
		{
			flag=1;
			mp.clear();
			while(q.size())q.pop();
			for(int i=1;i<=n;i++)
			{
				if(mp[a[i]].size()==0)q.push(a[i]);
				mp[a[i]].pb(i);
			}
			ans.clear();
			flag=1;
			while(q.size())
			{
				int u=q.top();
				q.pop();
				if(u==sum)break;
				if(mp[u].size()==1)
				{
					flag=0;
					break;
				}
				if(mp[u].size()%3==0)
				{
					for(int i=0;i<mp[u].size();i+=3)
					{
						int x=mp[u][i],y=mp[u][i+1],z=mp[u][i+2];
						if(x>y)swap(x,y);
						if(y>z)swap(y,z);
						if(x>y)swap(x,y);
						if(y>z)swap(y,z);
						ans.pb({3,x,y,z});
						mp[u*3].pb(x);
					}
				}
				else if(mp[u].size()%3==1)
				{
					for(int i=0;i<mp[u].size()-4;i+=3)
					{
						int x=mp[u][i],y=mp[u][i+1],z=mp[u][i+2];
						if(x>y)swap(x,y);
						if(y>z)swap(y,z);
						if(x>y)swap(x,y);
						if(y>z)swap(y,z);
						ans.pb({3,x,y,z});
						mp[u*3].pb(x);
					}
					int x=mp[u][mp[u].size()-4],y=mp[u][mp[u].size()-3];
					if(x>y)swap(x,y);
					ans.pb({2,x,y,0});
					mp[u*2].pb(x);
					x=mp[u][mp[u].size()-2],y=mp[u][mp[u].size()-1];
					if(x>y)swap(x,y);
					ans.pb({2,x,y,0});
					mp[u*2].pb(x);
				}
				else if(mp[u].size()%3==2)
				{
					for(int i=0;i<mp[u].size()-2;i+=3)
					{
						int x=mp[u][i],y=mp[u][i+1],z=mp[u][i+2];
						if(x>y)swap(x,y);
						if(y>z)swap(y,z);
						if(x>y)swap(x,y);
						if(y>z)swap(y,z);
						ans.pb({3,x,y,z});
						mp[u*3].pb(x);
					}
					int x=mp[u][mp[u].size()-2],y=mp[u][mp[u].size()-1];
					if(x>y)swap(x,y);
					ans.pb({2,x,y,0});
					mp[u*2].pb(x);
				}
			}
			if(!flag)puts("No");
			else
			{
				puts("Yes");
				writech(ans.size(),'\n');
				for(auto x:ans)
				{
					writech(x.op,' ');
					if(x.op==2)
					{
						writech(x.a,' ');
						writech(x.b,'\n');
					}
					else
					{
						writech(x.a,' ');
						writech(x.b,' ');
						writech(x.c,'\n');
					}
				}
			}
		}
		else
		{
			puts("Yes");
			writech(ans.size(),'\n');
			for(auto x:ans)
			{
				writech(x.op,' ');
				if(x.op==2)
				{
					writech(x.a,' ');
					writech(x.b,'\n');
				}
				else
				{
					writech(x.a,' ');
					writech(x.b,' ');
					writech(x.c,'\n');
				}
			}
		}
	}
	Code by MCYYDS
}
