#include <bits/stdc++.h>
using namespace std;

const int INF=1e9;
const int NEG=-1e9;

struct SegTree
{
    int n;
    vector<int> cnt,h;

    void init(int m)
    {
        n=1;
        while(n<m) n<<=1;
        cnt.assign(n<<1,0);
        h.assign(n<<1,NEG);
    }

    void build(vector<int> &c,int maxc)
    {
        for(int i=0;i<=maxc;i++)
        {
            int p=n+i;
            cnt[p]=c[i];
            h[p]=(c[i]?i:NEG);
        }

        for(int p=n-1;p>=1;p--)
        {
            pull(p);
        }
    }

    void pull(int p)
    {
        int l=p<<1,r=l|1;
        cnt[p]=cnt[l]+cnt[r];
        h[p]=max(h[l],h[r]-cnt[l]);
    }

    void update(int pos,int delta)
    {
        int p=n+pos;
        cnt[p]+=delta;

        if(cnt[p]>0) h[p]=pos;
        else h[p]=NEG;

        for(p>>=1;p;p>>=1)
        {
            pull(p);
        }
    }

    int getH()
    {
        return h[1];
    }
};

int n,q;
vector<int> c,t;

int solve()
{
    SegTree seg;
    int maxc=n+1;

    vector<int> num(maxc+1,0);

    for(int i=1;i<=n;i++)
    {
        int x=min(c[i],maxc);
        num[x]++;
    }

    seg.init(maxc+1);
    seg.build(num,maxc);

    vector<pair<int,int>> ev;

    for(int i=1;i<=n;i++)
    {
        if(t[i]>=0)
        {
            ev.push_back({t[i],i});
        }
    }

    sort(ev.begin(),ev.end());

    int S=0;
    int ptr=0;

    while(ptr<(int)ev.size())
    {
        int T=ev[ptr].first;

        while(ptr<(int)ev.size()&&ev[ptr].first==T)
        {
            int id=ev[ptr].second;
            ptr++;

            int x=min(c[id],maxc);
            seg.update(x,-1);
            S++;
        }

        if(seg.getH()<=S)
        {
            return T;
        }
    }

    return -1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>q;

    c.resize(n+1);
    t.resize(n+1);

    for(int i=1;i<=n;i++)
    {
        cin>>c[i]>>t[i];
    }

    cout<<solve()<<'\n';

    while(q--)
    {
        int id,x,y;
        cin>>id>>x>>y;

        c[id]=x;
        t[id]=y;

        cout<<solve()<<'\n';
    }

    return 0;
}