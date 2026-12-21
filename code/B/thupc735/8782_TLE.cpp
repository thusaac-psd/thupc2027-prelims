#include<bits/stdc++.h>
using namespace std;

const int INF=1e9;

int n,ml,ans;

vector<string> s;

vector<int> d1,d2;

inline long long read();
inline void write(long long x);
inline void endl();
inline void kg();

struct Trie
{
	int n,num;

	vector<int> head,to,nxt;
	vector<char> ch;

	vector<int> dep,fail;

	vector<int> hs,sn,term;

	Trie(int _n):n(_n)
	{
		num=1;
		head.assign(1,-1);
		dep.assign(1,0);
		fail.assign(1,0);
		hs.assign(1,-1);
		term.assign(n,-1);
		sn.assign(n,-1);
	}

	int newNode(int d)
	{
		head.push_back(-1);
		dep.push_back(d);
		fail.push_back(0);
		hs.push_back(-1);
		return num++;
	}

	int findChild(int u,char c)
	{
		for(int e=head[u];e!=-1;e=nxt[e])
		{
			if(ch[e]==c)
			{
				return to[e];
			}
		}
		return -1;
	}

	void insert(const string &str,int id,bool rev)
	{
		int u=0;
		if(!rev)
		{
			for(char c:str)
			{
				int v=findChild(u,c);
				if(v==-1)
				{
					v=newNode(dep[u]+1);
					int e=to.size();
					to.push_back(v);
					ch.push_back(c);
					nxt.push_back(head[u]);
					head[u]=e;
				}
				u=v;
			}
		}
		else
		{
			for(int p=(int)str.size()-1;p>=0;p--)
			{
				char c=str[p];
				int v=findChild(u,c);
				if(v==-1)
				{
					v=newNode(dep[u]+1);
					int e=to.size();
					to.push_back(v);
					ch.push_back(c);
					nxt.push_back(head[u]);
					head[u]=e;
				}
				u=v;
			}
		}
		term[id]=u;
		sn[id]=hs[u];
		hs[u]=id;
	}

	void buildFail()
	{
		vector<int> q;
		q.reserve(num);
		for(int e=head[0];e!=-1;e=nxt[e])
		{
			int v=to[e];
			fail[v]=0;
			q.push_back(v);
		}
		for(int qi=0;qi<(int)q.size();qi++)
		{
			int u=q[qi];
			for(int e=head[u];e!=-1;e=nxt[e])
			{
				int v=to[e];
				char c=ch[e];
				int f=fail[u];
				while(f&&findChild(f,c)==-1)
				{
					f=fail[f];
				}
				int w=findChild(f,c);
				if(w!=-1&&w!=v)
				{
					fail[v]=w;
				}
				else
				{
					fail[v]=0;
				}
				q.push_back(v);
			}
		}
	}

	vector<int> widest()
	{
		vector<int> dist(num+n,-1);
		vector<char> done(num+n,0);
		priority_queue<pair<int,int>> pq;
		dist[num]=INF;
		pq.push({INF,num});
		while(!pq.empty())
		{
			int d=pq.top().first,u=pq.top().second;
			pq.pop();
			if(done[u])
			{
				continue;
			}
			if(d!=dist[u])
			{
				continue;
			}
			done[u]=1;
			if(u>=num)
			{
				int id=u-num;
				for(int v=term[id];v;v=fail[v])
				{
					int cand=min(d,dep[v]);
					if(cand>dist[v])
					{
						dist[v]=cand;
						pq.push({cand,v});
					}
				}
			}
			else
			{
				for(int e=head[u];e!=-1;e=nxt[e])
				{
					int v=to[e];
					if(d>dist[v])
					{
						dist[v]=d;
						pq.push({d,v});
					}
				}
				for(int id=hs[u];id!=-1;id=sn[id])
				{
					int v=num+id;
					if(d>dist[v])
					{
						dist[v]=d;
						pq.push({d,v});
					}
				}
			}
		}
		vector<int> res(n);
		for(int i=0;i<n;i++)
		{
			res[i]=dist[num+i];
		}
		return res;
	}
};

int main()
{
//	freopen("","r",stdin);
//	freopen("","w",stdout);

	n=read();
	s.resize(n);
	ml=INF;
	for(int i=0;i<n;i++)
	{
		cin>>s[i];
		ml=min(ml,(int)s[i].size());
	}
	if(n==1)
	{
		write(s[0].size());
		endl();
		return 0;
	}
	{
		Trie t(n);
		for(int i=0;i<n;i++)
		{
			t.insert(s[i],i,false);
		}
		t.buildFail();
		d1=t.widest();
	}
	{
		Trie t(n);
		for(int i=0;i<n;i++)
		{
			t.insert(s[i],i,true);
		}
		t.buildFail();
		d2=t.widest();
	}
	ans=INF;
	for(int i=0;i<n;i++)
	{
		ans=min(ans,min(d1[i]<0?0:d1[i],d2[i]<0?0:d2[i]));
	}
	write(ans);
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