#include<bits/stdc++.h>
using namespace std;

const int MAXN=150005;

int n,ln[MAXN],off[MAXN];

string s[MAXN];

vector<unsigned long long> h;

unsigned long long base;

inline long long read();
inline void write(long long x);
inline void endl();
inline void kg();

unsigned long long qpow(unsigned long long a,int b)
{
	unsigned long long res=1;
	while(b)
	{
		if(b&1)
		{
			res*=a;
		}
		a*=a;
		b>>=1;
	}
	return res;
}

bool check(int l)
{
	if(l==0)
	{
		return true;
	}
	for(int i=1;i<=n;i++)
	{
		if(ln[i]<l)
		{
			return false;
		}
	}
	unsigned long long pw=qpow(base,l);
	vector<unsigned long long> vals;
	vals.reserve(2*n);
	for(int i=1;i<=n;i++)
	{
		int st=off[i];
		vals.push_back(h[st+l]-h[st]*pw);
		vals.push_back(h[st+ln[i]]-h[st+ln[i]-l]*pw);
	}
	sort(vals.begin(),vals.end());
	vals.erase(unique(vals.begin(),vals.end()),vals.end());
	int m=vals.size();
	vector<int> head(m,-1),rh(m,-1);
	vector<int> from(n),to(n),nxt(n),rto(n),rnxt(n);
	for(int i=1;i<=n;i++)
	{
		int st=off[i];
		int u=lower_bound(vals.begin(),vals.end(),h[st+l]-h[st]*pw)-vals.begin();
		int v=lower_bound(vals.begin(),vals.end(),h[st+ln[i]]-h[st+ln[i]-l]*pw)-vals.begin();
		int id=i-1;
		from[id]=u;
		to[id]=v;
		nxt[id]=head[u];
		head[u]=id;
		rto[id]=u;
		rnxt[id]=rh[v];
		rh[v]=id;
	}
	// Kosaraju 第一遍
	vector<char> vis(m,0);
	vector<int> it=head,ord;
	ord.reserve(m);
	for(int st=0;st<m;st++)
	{
		if(vis[st])
		{
			continue;
		}
		vector<int> stk;
		stk.push_back(st);
		vis[st]=1;
		while(!stk.empty())
		{
			int u=stk.back();
			int &e=it[u];
			while(e!=-1&&vis[to[e]])
			{
				e=nxt[e];
			}
			if(e==-1)
			{
				ord.push_back(u);
				stk.pop_back();
			}
			else
			{
				int v=to[e];
				e=nxt[e];
				vis[v]=1;
				stk.push_back(v);
			}
		}
	}
	// 第二遍
	vector<int> comp(m,-1);
	int cid=0;
	for(int idx=m-1;idx>=0;idx--)
	{
		int st=ord[idx];
		if(comp[st]!=-1)
		{
			continue;
		}
		comp[st]=cid;
		vector<int> stk;
		stk.push_back(st);
		while(!stk.empty())
		{
			int u=stk.back();
			stk.pop_back();
			for(int e=rh[u];e!=-1;e=rnxt[e])
			{
				int v=rto[e];
				if(comp[v]==-1)
				{
					comp[v]=cid;
					stk.push_back(v);
				}
			}
		}
		cid++;
	}
	int tg=-1;
	for(int i=0;i<n;i++)
	{
		int u=from[i];
		if(comp[u]!=comp[to[i]])
		{
			return false;
		}
		if(tg==-1)
		{
			tg=comp[u];
		}
		else if(comp[u]!=tg)
		{
			return false;
		}
	}
	return true;
}

int main()
{
//	freopen("","r",stdin);
//	freopen("","w",stdout);

	n=read();
	int tot=0;
	for(int i=1;i<=n;i++)
	{
		cin>>s[i];
		ln[i]=s[i].size();
		tot+=ln[i];
	}
	base=chrono::steady_clock::now().time_since_epoch().count();
	base=base%1000000007+257;
	if(base%2==0)
	{
		base++;
	}
	h.assign(tot+1,0);
	int pos=0;
	for(int i=1;i<=n;i++)
	{
		off[i]=pos;
		for(char c:s[i])
		{
			h[pos+1]=h[pos]*base+(c-'a'+1);
			pos++;
		}
	}
	int low=0,high=1e9;
	for(int i=1;i<=n;i++)
	{
		high=min(high,ln[i]);
	}
	while(low<high)
	{
		int mid=(low+high+1)/2;
		if(check(mid))
		{
			low=mid;
		}
		else
		{
			high=mid-1;
		}
	}
	write(low);
	endl();
	return 0;
}
inline long long read()
{
    long long x=0;
    bool f=false;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')f=true;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        x=(x<<1)+(x<<3)+(ch^48);
        ch=getchar();
    }
    return f?-x:x;
}
inline void write(long long x)
{
    if(x==0)
    {
        putchar('0');
        return;
    }
    if(x<0)
    {
        putchar('-');
        x=-x;
    }
    char buf[21];
    int idx=0;
    while(x>0)
    {
        buf[idx++]=x%10+'0';
        x/=10;
    }
    for(int i=idx-1;i>=0;i--)
    {
        putchar(buf[i]);
    }
}
inline void endl()
{
    putchar('\n');
}
inline void kg()
{
    putchar(' ');
}