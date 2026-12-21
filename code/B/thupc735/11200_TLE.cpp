#include<bits/stdc++.h>
using namespace std;

const int INF=1e9;

int n,md,num,ms;

vector<string> s;

int *head,*dep,*fail,*hs,*to,*nxt,*term,*sn;

char *ch;

int *d1,*d2;

inline long long read();
inline void write(long long x);
inline void endl();
inline void kg();

inline int findChild(int u,char c)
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

inline void pushNode(int v,int d,int *dist,int *bn,int *bh)
{
	if(d<=0)
	{
		return;
	}
	if(dist[v]!=-1)
	{
		return;
	}
	dist[v]=d;
	bn[v]=bh[d];
	bh[d]=v;
}

void build(bool rev,int *ans)
{
	head=new int[ms];
	dep=new int[ms];
	fail=new int[ms];
	hs=new int[ms];
	to=new int[ms];
	nxt=new int[ms];
	ch=new char[ms];
	term=new int[n];
	sn=new int[n];

	for(int i=0;i<n;i++)
	{
		term[i]=-1;
		sn[i]=-1;
	}

	num=1;
	md=0;

	head[0]=-1;
	dep[0]=0;
	fail[0]=0;
	hs[0]=-1;

	for(int i=0;i<n;i++)
	{
		int u=0;

		if(!rev)
		{
			for(char c:s[i])
			{
				int v=findChild(u,c);

				if(v==-1)
				{
					v=num++;

					head[v]=-1;
					dep[v]=dep[u]+1;
					fail[v]=0;
					hs[v]=-1;

					md=max(md,dep[v]);

					int e=v-1;

					to[e]=v;
					ch[e]=c;
					nxt[e]=head[u];
					head[u]=e;
				}

				u=v;
			}
		}
		else
		{
			for(int p=(int)s[i].size()-1;p>=0;p--)
			{
				char c=s[i][p];
				int v=findChild(u,c);

				if(v==-1)
				{
					v=num++;

					head[v]=-1;
					dep[v]=dep[u]+1;
					fail[v]=0;
					hs[v]=-1;

					md=max(md,dep[v]);

					int e=v-1;

					to[e]=v;
					ch[e]=c;
					nxt[e]=head[u];
					head[u]=e;
				}

				u=v;
			}
		}

		term[i]=u;

		sn[i]=hs[u];
		hs[u]=i;
	}

	// AC 自动机 fail
	int *q=new int[num];
	int ql=0,qr=0;

	for(int e=head[0];e!=-1;e=nxt[e])
	{
		int v=to[e];
		fail[v]=0;
		q[qr++]=v;
	}

	while(ql<qr)
	{
		int u=q[ql++];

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

			q[qr++]=v;
		}
	}

	delete[] q;

	// 最大瓶颈路径
	int tot=num+n;

	int *dist=new int[tot],*bn=new int[tot],*bh=new int[md+2];

	memset(dist,-1,tot*sizeof(int));
	memset(bn,-1,tot*sizeof(int));
	memset(bh,-1,(md+2)*sizeof(int));

	dist[num]=md+1;

	for(int v=term[0];v;v=fail[v])
	{
		pushNode(v,dep[v],dist,bn,bh);
	}

	for(int d=md;d>=1;d--)
	{
		while(bh[d]!=-1)
		{
			int u=bh[d];
			bh[d]=bn[u];

			if(u>=num)
			{
				int id=u-num;

				for(int v=term[id];v;v=fail[v])
				{
					int cand=min(d,dep[v]);
					pushNode(v,cand,dist,bn,bh);
				}
			}
			else
			{
				for(int e=head[u];e!=-1;e=nxt[e])
				{
					int v=to[e];
					pushNode(v,d,dist,bn,bh);
				}

				for(int id=hs[u];id!=-1;id=sn[id])
				{
					int v=num+id;
					pushNode(v,d,dist,bn,bh);
				}
			}
		}
	}

	for(int i=0;i<n;i++)
	{
		ans[i]=dist[num+i];
	}

	delete[] dist;
	delete[] bn;
	delete[] bh;

	delete[] head;
	delete[] dep;
	delete[] fail;
	delete[] hs;
	delete[] to;
	delete[] nxt;
	delete[] ch;
	delete[] term;
	delete[] sn;
}

int main()
{
//	freopen("","r",stdin);
//	freopen("","w",stdout);

	n=read();

	s.resize(n);

	int tot=0;

	for(int i=0;i<n;i++)
	{
		cin>>s[i];
		tot+=s[i].size();
	}

	if(n==1)
	{
		write(s[0].size());
		endl();
		return 0;
	}

	ms=tot+5;

	d1=new int[n];
	d2=new int[n];

	build(false,d1);
	build(true,d2);

	int ans=INF;

	for(int i=0;i<n;i++)
	{
		ans=min(ans,min(d1[i]<0?0:d1[i],d2[i]<0?0:d2[i]));
	}

	write(ans);
	endl();

	delete[] d1;
	delete[] d2;

	return 0;
}

inline long long read()
{
    long long x=0;
    bool f=false;
    char c=getchar();

    while(c<'0'||c>'9')
    {
        if(c=='-')f=true;
        c=getchar();
    }

    while(c>='0'&&c<='9')
    {
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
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