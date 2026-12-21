#include<bits/stdc++.h>
#define pl pair<long long int,long long int>
using namespace std;
constexpr long long int mod=998244353;
mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
long long int t,n;
string s;
vector<pl> ans;
int main()
{
    //ios::sync_with_stdio(0);
    //cin.tie(0);cout.tie(0);
    t=1;//cin>>t;  
    while(t--)
    {
        cin>>n;ans.clear();
        int l=n-1>>1;
        for(int i=1;i<=(n+1)/2;++i) ans.push_back({i,i+l});
        cout<<ans.size()<<'\n';
        for(auto [x,y]:ans) cout<<x<<' '<<y<<'\n';
        cout.flush();
        cin>>s;
        long long int x=n,y=n;
        for(int i=0;i<ans.size();++i)
            if(s[i]=='1') x=ans[i].first,y=ans[i].second;
        if(x!=y)
        {
            for(int i=0;i<ans.size();++i)
                if(s[i]=='1') x=max(x,ans[i].first),y=min(y,ans[i].second);
                else if(ans[i].second>y) y=min(y,ans[i].first-1);
                else x=max(x,ans[i].second+1);
        }
        assert(x==y);
        cout<<x<<'\n';
        cout.flush();
    }
    return 0;
}