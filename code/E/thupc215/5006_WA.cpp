#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
vector<pair<int,int> > s;
int t[maxn];
void build(int l,int r,int rt)
{
    if(l==r)
        return;
    int mid=l+r>>1;
    s.push_back({l,r});
    t[rt]=s.size();
    build(l,mid,rt<<1);
    build(mid+1,r,rt<<1|1);
}
void find(int l,int r,int rt)
{
    if(l==r)
        return cout<<l,void();
    int mid=l+r>>1;
    find(l,mid,rt<<1);
    find(mid+1,r,rt<<1|1);
} 
int main()
{
    int n;
    cin>>n;  
    for(int i=1;i<=n/2;i++)
        s.push_back({i,n/2+i});
    char a[maxn];
    int m=s.size();
    cout<<m<<endl;
    for(auto [l,r]:s)
        cout<<l<<' '<<r<<endl;
    int pd=0;
        for(int i=1;i<=m;i++)
    {
        cin>>a[i];
        if(a[i]=='1')
            ++t[s[i].first],--t[s[i].second+1];
        if(a[i]=='1')
            pd=1;
    }
    if(pd==0)
    {
        cout<<n<<endl;
    }
    else
    {
        if(a[1]=='0')
        {
            for(int i=1;i<=n;i++)
                if(a[i]=='1')
                {
                    return cout<<i+n/2<<endl,0;
                }
        }
        else
        {
            for(int i=1;i<=n;i++)
            {
                if(a[i]=='0')
                {
                    return cout<<i-1<<endl,0;
                }
            }
        }
    }
    return 0;
}