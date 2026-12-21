#include<bits/stdc++.h>
#define int long long
#define QwQ return 0;
#define awa return
#define endl '\n' 
#define fios ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define EPS 1e-8
#define INF 0x7fffffff
#define vec(a,n) vector<int> a(n+5,0)
#define vec2(a,n,m) vector< vector<int> > a(n+5,vector<int>(m+5,0))
#define DEBUG "L= "<< setw(2)<< __LINE__ << ":  "  
#ifdef DEBUG
#define print(a) cout<<DEBUG<<#a << ": " <<(a)<<endl
#define prin2(a, b) cout <<DEBUG<<":  "<< #a<<": "<< (a)<<" "<<#b<< ": "<<(b)<<endl
#define prinl(a) do{cout<<DEBUG<<endl;int s=min((int)a.size(),(int)16);for(int i=0;i<s;i++)cout<<setw(4)<<i<<" \n"[i==s-1];int num=0;for(auto i:a){cout<<setw(4)<<i<<"\n "[bool(++num%s)];}cout<<endl;}while(0)
#endif
using namespace std;
typedef pair<int,int> pii;
typedef vector<int> vec;
typedef vector< vector<int> > vec2;
const int CJR=998244353;
const int maxn=2e5+1e3;

struct op{
    int d;
    vector<int> id;
};

pii f(int x)
{
    int p=0,q=0;
    while(x%2==0)
    {
        x/=2;
        p++;
    }
    while(x%3==0)
    {
        x/=3;
        q++;
    }
    return {p,q};
}

bool getPQ(int x,int &p,int &q)
{
    p=q=0;
    while(x%2==0)
    {
        x/=2;
        p++;
    }
    while(x%3==0)
    {
        x/=3;
        q++;
    }
    return x==1;
}

void solve()
{
    int n,d=0,top=0;
    cin>>n;
    vec(a,n);
    vector<pii> p(n+5,{0,0});
    for(int i=1;i<=n;i++)
    {   
        cin>>a[i];
        d=gcd(d,a[i]);
    }
    map<int,vector<int> > pos;
    for(int i=1;i<=n;i++)
        pos[a[i]].push_back(i);
    for(int i=1;i<=n;i++)
        a[i]/=d;
    sort(a.begin()+1,a.begin()+n+1);
    for(int i=1;i<=n;i++)
    {
        if(a[i-1]!=a[i])
        {
            p[++top].first=a[i];
            p[top].second++;
        }
        else
        {
            p[top].second++;
        }
    }

    int S=0;
    for(int i=1;i<=top;i++)
    {
        int pp,qq;
        if(!getPQ(p[i].first,pp,qq))
        {
            cout<<"No"<<endl;
            return;
        }
        S+=p[i].first*p[i].second;
    }

    int P,Q;
    if(!getPQ(S,P,Q))
    {
        cout<<"No"<<endl;
        return;
    }

    vector<op> ans;
    map<int,vector<int> > mp;
    priority_queue<int,vector<int>,greater<int> > pq;

    for(int i=1;i<=top;i++)
    {
        int v=p[i].first;
        mp[v]=pos[v*d];
        pq.push(v);
    }

    while(!pq.empty())
    {
        int v=pq.top();
        pq.pop();

        auto it=mp.find(v);
        if(it==mp.end()||it->second.empty())
            continue;

        vector<int> ids=it->second;
        mp.erase(it);
        int c=(int)ids.size();

        if(v==S)
        {
            if(c==1)
            {
                cout<<"Yes"<<endl;
                cout<<ans.size()<<endl;
                for(auto &op:ans)
                {
                    cout<<op.d;
                    for(int id:op.id)
                        cout<<" "<<id;
                    cout<<endl;
                }
            }
            else
                cout<<"No"<<endl;
            return;
        }
        if(c==1)
        {
            cout<<"No"<<endl;
            return;
        }

        pii t=f(v);
        int rem2=P-t.first,rem3=Q-t.second;
        int pa=c&1,maxY=c/3;
        while(maxY>=0&&(maxY&1)!=pa)
            maxY--;

        int minY=pa;
        if(minY>maxY)
        {
            cout<<"No"<<endl;
            return;
        }

        int y=(rem2>=rem3?minY:maxY),x=(c-3*y)/2,ptr=0;
        for(int i=0;i<x;i++)
        {
            vector<int> g={ids[ptr],ids[ptr+1]};
            ptr+=2;
            sort(g.begin(),g.end());
            ans.push_back({2,g});
            int keep=g[0];
            int nv=2*v;
            if(mp.find(nv)==mp.end())
                pq.push(nv);
            mp[nv].push_back(keep);
        }
        for(int i=0;i<y;i++)
        {
            vector<int> g={ids[ptr],ids[ptr+1],ids[ptr+2]};
            ptr+=3;
            sort(g.begin(),g.end());
            ans.push_back({3,g});
            int keep=g[0];
            int nv=3*v;
            if(mp.find(nv)==mp.end())
                pq.push(nv);
            mp[nv].push_back(keep);
        }
    }
    cout<<"No"<<endl;
}
 
signed main()
{
    fios
    int _=1;
    cin>>_;
    while(_--)
    {
        solve();
    }
    QwQ
}
