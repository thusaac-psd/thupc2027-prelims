#include<bits/stdc++.h>
#define N 200005
using namespace std;
using ll=long long;
int n;
ll sum;
struct node
{
    int id;ll val;
    bool operator <(const node& t)const
    {
        return val<t.val;
    }
}a[N];
int tot,ch[N*5][3],v[N*5];
set<pair<ll,int>> s;
bool check(ll x)
{
    while(x%2==0) x/=2;
    while(x%3==0) x/=3;
    return x==1;
}
map<ll,vector<int>> id;
int dfs(int now)
{
    if(ch[now][0]==0)
    {
        int i=id[v[now]].back();
        id[v[now]].pop_back();
        return i;
    }
    if(ch[now][2]==0)
    {
        int x=dfs(ch[now][0]);
        int y=dfs(ch[now][1]);
        printf("2 %d %d\n",x,y);
        return min(x,y);
    }
    else
    {
        int x=dfs(ch[now][0]);
        int y=dfs(ch[now][1]);
        int z=dfs(ch[now][2]);
        printf("3 %d %d %d\n",x,y,z);
        return min({x,y,z});
    }
    return -1;
}
void solve()
{
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i].val),a[i].id=i;
    sort(a+1,a+n+1);
    sum=0;
    for(int i=1;i<=n;i++) sum+=a[i].val;
    for(int i=1;i<=tot;i++) ch[i][0]=ch[i][1]=ch[i][2]=0;
    tot=1,s.clear(),s.insert(make_pair(sum,1));
    int p=n;
    while(p>=1)
    {
        bool flg=false;
        for(auto [val,id]:s)
        {
            if(val==a[p].val)
            {
                s.erase(make_pair(val,id));
                p--;
                flg=true;
                break;
            }
            if(val%a[p].val==0&&check(val/a[p].val))
            {
                if((val/a[p].val)%2==0)
                {
                    s.erase(make_pair(val,id));
                    ch[id][0]=++tot,s.insert(make_pair(val/2,tot)),v[tot]=val/2;
                    ch[id][1]=++tot,s.insert(make_pair(val/2,tot)),v[tot]=val/2;
                }
                else
                {
                    s.erase(make_pair(val,id));
                    ch[id][0]=++tot,s.insert(make_pair(val/3,tot)),v[tot]=val/3;
                    ch[id][1]=++tot,s.insert(make_pair(val/3,tot)),v[tot]=val/3;
                    ch[id][2]=++tot,s.insert(make_pair(val/3,tot)),v[tot]=val/3;
                }
                flg=true;
                break;
            }
        }
        if(!flg)
        {
            puts("No");
            return;
        }
    }
    id.clear();
    for(int i=1;i<=n;i++) id[a[i].val].push_back(a[i].id);
    puts("Yes");
    dfs(1);
    return;
}
int main()
{
    int t;
    scanf("%d",&t);
    while(t--) solve();
    return 0;
}