#include<bits/stdc++.h>
#define int long long
using namespace std;
using ll=long long;

void Solve()
{
    int n;
    cin>>n;
    vector<ll> a(n+5);
    map<ll,int> tong;
    ll sum=0;
    for(int i=1;i<=n;i++)
        cin>>a[i],sum+=a[i],tong[a[i]]++;
    ll now=sum;
    vector<pair<ll,ll>> ans;
    map<int,vector<int>> pos;
    for(int i=1;i<=n;i++)
        pos[a[i]].push_back(i);
    while(1)
    {
        int cnt=0;
        ll tmp=now;
        while(tmp%2==0) cnt++,tmp/=2;
        // cerr<<now<<" ===========\n";
        while(tmp!=now)
        {
            // cerr<<tmp<<":"<<tong[tmp]<<" -> ";
            if(tong.count(tmp))
            {
                if(now%3==0)
                {
                    if(tong[tmp]<0)
                    {
                        tong[tmp/3]-=3*(-tong[tmp]);
                        for(int i=1;i<=-tong[tmp];i++)
                        {
                            ans.push_back({tmp/3,3});
                            if(ans.size()>=n)
                            {
                                cout<<"NO\n";return;
                            }
                        }
                        tong[tmp]=0;
                    }
                    if(tong[tmp]%2!=0)
                    {
                        tong[tmp]++;
                        tong[tmp/3]-=3;
                        ans.push_back({tmp/3,3});
                    }
                }

                if(tong[tmp]<0 || tong[tmp]%2)
                {
                    cout<<"NO\n";return;
                }
                // cerr<<tong[tmp]<<"\n";
                tong[tmp*2]+=tong[tmp]/2;
                for(int i=1;i<=tong[tmp]/2;i++)
                {
                    ans.push_back({tmp,2});
                    if(ans.size()>=n)
                    {
                        cout<<"NO\n";return;
                    }
                }
                tong[tmp]=0;
            }
            
            tmp*=2;
        }
        if(now%3) break;
        now/=3;
    }
    while(now!=sum)
    {
        if(tong.count(now))
        {
            ll num=tong[now]/3;
            for(int i=1;i<=num;i++)
            {
                ans.push_back({now,3});
                if(ans.size()>=n)
                {
                    cout<<"NO\n";return;
                }
            }
            tong[now]-=num*3;
            tong[now*3]+=num;
        }
        now*=3;
    }
    if(tong[sum]!=1)
    {
        cout<<"NO\n";return;
    }
    for(auto [_,cnt]:tong)
    {
        if(cnt==0) continue;
        if(_!=sum)
        {
            cout<<"NO\n";return;
        }
    }
    cout<<"YES\n";
    sort(ans.begin(),ans.end());
    cout<<ans.size()<<"\n";
    for(auto [val,num]:ans)
    {
        cout<<num<<" ";
        vector<int> tmp;
        for(int i=1;i<=num;i++)
        {
            tmp.push_back(pos[val].back());
            pos[val].pop_back();
        }
        sort(tmp.begin(),tmp.end());
        for(auto x:tmp)
            cout<<x<<" ";
        cout<<"\n";
        pos[val*num].push_back(tmp[0]);
    }

}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t=1;
    cin>>t;
    while(t--) Solve();
    return 0;
}
