#include<bits/stdc++.h>
#define N 200005
#define fir first
#define sec second
#define MP make_pair
using namespace std;
using ll=long long;
int n;
ll a[N],sum;
set<pair<ll,int>,greater<pair<ll,int>>> s;
vector<tuple<int,int,int>> ans;
bool check(ll x)
{
    while(x%2==0) x/=2;
    while(x%3==0) x/=3;
    return x==1;
}
constexpr ll B1=998244353,mod1=1e9+7,B2=998244853,mod2=1e9+9;
pair<ll,ll> gethsh()
{
    ll hsh1=0,hsh2=0;
    for(auto [x,id]:s) hsh1=(hsh1*B1%mod1+x)%mod1,hsh2=(hsh2*B2%mod2+x)%mod2;
    return MP(hsh1,hsh2);
}
map<pair<ll,ll>,bool> vis;
bool dfs()
{
    auto H=gethsh();
    if(vis.find(H)!=vis.end()) return vis[H];
    if(s.size()==1) return vis[H]=true;
    ll val=s.begin()->fir;
    int cnt=0;
    vector<int> id;
    while(val==s.begin()->fir) id.push_back(s.begin()->sec),cnt++,s.erase(s.begin());
    if(cnt==1)
    {
        for(auto i:id) s.insert(MP(val,i));
        return vis[H]=false;
    }
    int cnt2,cnt3;
    if(cnt%2==0) cnt2=cnt/2,cnt3=0;
    else cnt2=(cnt-3)/2,cnt3=1;
    while(cnt2>=0&&cnt3>=0)
    {
        if(cnt2>0&&val%2!=0) continue;
        if(cnt3>0&&val%3!=0) continue;
        int p=0;
        for(int i=1;i<=cnt2;i++) ans.push_back(make_tuple(id[p],id[p+1],-1)),s.insert(MP(val/2,min(id[p],id[p+1]))),p+=2;
        for(int i=1;i<=cnt3;i++) ans.push_back(make_tuple(id[p],id[p+1],id[p+2])),s.insert(MP(val/3,min({id[p],id[p+1],id[p+2]}))),p+=3;
        if(dfs()) return vis[H]=true;
        p=0;
        for(int i=1;i<=cnt2;i++) ans.pop_back(),s.erase(MP(val/2,min(id[p],id[p+1]))),p+=2;
        for(int i=1;i<=cnt3;i++) ans.pop_back(),s.erase(MP(val/3,min({id[p],id[p+1],id[p+2]}))),p+=3;
    }
    for(auto i:id) s.insert(MP(val,i));
    return vis[H]=false;
}
void solve()
{
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    s.clear(),ans.clear(),sum=0;
    for(int i=1;i<=n;i++) sum+=a[i];
    for(int i=1;i<=n;i++) if(sum%a[i]!=0||!check(sum/a[i])) return puts("No"),void();
    for(int i=1;i<=n;i++) s.insert(MP(sum/a[i],i));
    if(dfs())
    {
        puts("Yes");
        for(auto [i,j,k]:ans)
        {
            if(k==-1) printf("2 %d %d\n",i,j);
            else printf("3 %d %d %d\n",i,j,k);
        }
        return;
    }
    else
    {
        puts("No");
        return;
    }
}
int main()
{
    int t;
    scanf("%d",&t);
    while(t--) solve();
    return 0;
}