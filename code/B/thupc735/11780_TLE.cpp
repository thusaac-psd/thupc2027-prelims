#include<bits/stdc++.h>
using namespace std;

const int MAXL=15000005;
const int MAXN=150005;
const int INF=1e9;

int n,md,num,totalLen;

vector<string> s;

int head[MAXL],dep[MAXL],fail[MAXL],hs[MAXL],par[MAXL];
int to[MAXL],nxt[MAXL];
char ch[MAXL];

int term[MAXN],sn[MAXN];

// fail 树反向表：revHead[u] -> 所有 fail 链经过 u 的歌曲
int revHead[MAXL],revNext[MAXL],revSong[MAXL];
int revCnt;

int dist[MAXL+MAXN],bucketNext[MAXL+MAXN];
int bucketHead[MAXL+2];

int d1[MAXN],d2[MAXN];

inline long long read();
inline void write(long long x);
inline void endl();

inline int findChild(int u,char c)
{
    int e=head[u];
    int pre=-1;

    while(e!=-1)
    {
        if(ch[e]==c)
        {
            if(pre!=-1)
            {
                nxt[pre]=nxt[e];
                nxt[e]=head[u];
                head[u]=e;
            }
            return to[e];
        }

        pre=e;
        e=nxt[e];
    }

    return -1;
}

inline void pushNode(int v,int d)
{
    if(d<=0) return;
    if(dist[v]!=-1) return;

    dist[v]=d;
    bucketNext[v]=bucketHead[d];
    bucketHead[d]=v;
}

void buildTrie()
{
    num=1;
    md=0;

    head[0]=-1;
    dep[0]=0;
    fail[0]=0;
    hs[0]=-1;
    par[0]=-1;

    memset(term,-1,n*sizeof(int));
    memset(sn,-1,n*sizeof(int));

    for(int i=0;i<n;i++)
    {
        int u=0;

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
                par[v]=u;

                md=max(md,dep[v]);

                int e=v-1;

                to[e]=v;
                ch[e]=c;
                nxt[e]=head[u];
                head[u]=e;
            }

            u=v;
        }

        term[i]=u;

        sn[i]=hs[u];
        hs[u]=i;
    }
}

void buildFail()
{
    int ql=0,qr=0;

    for(int e=head[0];e!=-1;e=nxt[e])
    {
        int v=to[e];
        fail[v]=0;
        bucketNext[qr++]=v;
    }

    while(ql<qr)
    {
        int u=bucketNext[ql++];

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

            if(w!=-1&&w!=v) fail[v]=w;
            else fail[v]=0;

            bucketNext[qr++]=v;
        }
    }
}

// 正图：歌曲 -> fail 祖先 -> trie 子树 -> 歌曲
void widestForward(int *ans)
{
    int tot=num+n;

    memset(dist,-1,tot*sizeof(int));
    memset(bucketNext,-1,tot*sizeof(int));
    memset(bucketHead,-1,(md+2)*sizeof(int));

    dist[num]=md+1;

    for(int v=term[0];v;v=fail[v])
    {
        pushNode(v,dep[v]);
    }

    for(int d=md;d>=1;d--)
    {
        while(bucketHead[d]!=-1)
        {
            int u=bucketHead[d];
            bucketHead[d]=bucketNext[u];

            if(u>=num)
            {
                int id=u-num;

                for(int v=term[id];v;v=fail[v])
                {
                    int cand=min(d,dep[v]);
                    pushNode(v,cand);
                }
            }
            else
            {
                for(int e=head[u];e!=-1;e=nxt[e])
                {
                    int v=to[e];
                    pushNode(v,d);
                }

                for(int id=hs[u];id!=-1;id=sn[id])
                {
                    int v=num+id;
                    pushNode(v,d);
                }
            }
        }
    }

    for(int i=0;i<n;i++)
    {
        ans[i]=dist[num+i];
    }
}

void buildRevFail()
{
    memset(revHead,-1,num*sizeof(int));

    revCnt=0;

    for(int i=0;i<n;i++)
    {
        for(int v=term[i];v;v=fail[v])
        {
            revSong[revCnt]=i;
            revNext[revCnt]=revHead[v];
            revHead[v]=revCnt++;
        }
    }
}

// 反图：
// 歌曲 -> 终止结点
// trie 儿子 -> 父亲
// 结点 u -> 所有 fail 链经过 u 的歌曲，边权 dep[u]
void widestReverse(int *ans)
{
    int tot=num+n;

    memset(dist,-1,tot*sizeof(int));
    memset(bucketNext,-1,tot*sizeof(int));
    memset(bucketHead,-1,(md+2)*sizeof(int));

    dist[num]=md+1;

    // 根歌曲 -> 自己的终止结点
    pushNode(term[0],md+1);

    for(int d=md+1;d>=1;d--)
    {
        while(bucketHead[d]!=-1)
        {
            int u=bucketHead[d];
            bucketHead[d]=bucketNext[u];

            if(u>=num)
            {
                int id=u-num;

                // 歌曲 -> 终止结点
                pushNode(term[id],d);
            }
            else
            {
                // trie 儿子 -> 父亲
                if(par[u]!=-1)
                {
                    pushNode(par[u],d);
                }

                // 结点 -> 所有 fail 链经过它的歌曲
                for(int e=revHead[u];e!=-1;e=revNext[e])
                {
                    int id=revSong[e];
                    int cand=min(d,dep[u]);
                    pushNode(num+id,cand);
                }
            }
        }
    }

    for(int i=0;i<n;i++)
    {
        ans[i]=dist[num+i];
    }
}

int main()
{
//    freopen("","r",stdin);
//    freopen("","w",stdout);

    n=read();

    s.resize(n);

    for(int i=0;i<n;i++)
    {
        cin>>s[i];
        totalLen+=s[i].size();
    }

    if(n==1)
    {
        write(s[0].size());
        endl();
        return 0;
    }

    buildTrie();
    buildFail();

    widestForward(d1);

    buildRevFail();

    widestReverse(d2);

    int ans=INF;

    for(int i=0;i<n;i++)
    {
        int x=(d1[i]<0?0:d1[i]);
        int y=(d2[i]<0?0:d2[i]);

        ans=min(ans,min(x,y));
    }

    write(ans);
    endl();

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