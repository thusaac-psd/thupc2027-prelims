//队内板子使用的模板代码来自 北京大学-摆烂人 下载链接找不到了。可能会有板子内容相同的情况。
#include<bits/stdc++.h>
using namespace std;
#define int long long
int T;
int n,s;
int g;
int tmp[200005];
int x,y;
int ans;
struct ANS{
    int n;
    int a,b,c;
} an[200005];
pair<pair<int,int>,int> a[200005];
pair<int,int> sum;
int nx[200005];
vector<int> id[200005];
pair<int,int> f(int x)
{
    int a=0,b=0;
    while(x%2==0)
    {
        ++a;
        x/=2;
    }
    while(x%3==0)
    {
        ++b;
        x/=3;
    }
    if(x!=1)    return {-1,-1};
    return {a,b};
}
int gcd(int a,int b)
{
    if(b==0)    return a;
    return gcd(b,a%b);
}
bool cmp(pair<pair<int,int>,int> x,pair<pair<int,int>,int> y)
{
    if(x.first.first!=y.first.first)    return x.first.first<y.first.first;
    return x.first.second>y.first.second;
}
signed main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>T;
    while(T--)
    {
        ans=0;
        s = 0;
        cin>>n;
        g=0;
        for(int i=1;i<=n;i++)
        {
            cin>>tmp[i];
            s+=tmp[i];
            g=gcd(g,tmp[i]);
        }
        s/=g;
        for(int i=1;i<=n;i++)   tmp[i]/=g;
        sum=f(s);
        x=sum.first;
        y=sum.second;
        // cerr<<x<<' '<<y<<'\n';
        for(int i=1;i<=n;i++)
        {
            a[i]={f(tmp[i]),i};
            // cerr<<i<<' '<<a[i].first.first<<' '<<a[i].first.second<<' '<<a[i].second<<'@'<<'\n';
            if(a[i].first.first<0||a[i].first.first>x||a[i].first.second<0||a[i].first.second>y)
            {
                cout<<"No\n";
            }
        }
        sort(a+1,a+n+1,cmp);
        for(int i=1;i<=n;i++)
        {
            // cerr<<i<<' '<<a[i].first.first<<' '<<a[i].first.second<<' '<<a[i].second<<'@'<<'\n';
        }
        for(int j=0;j<=y;j++)   nx[j]=0,id[j].clear();
        int t=1;
        for(int i=0;i<=x;i++)
        {
            for(int j=y;j>=0;j--)
            {
                // cerr<<i<<' '<<j<<' '<<nx[j]<<'\n';
                if(nx[j]&1)
                {
                    // cerr<<i<<' '<<j<<' '<<nx[j]<<'\n';
                    int need=3;
                    for(int k=j-1;k>=0;k--)
                    {
                        // cerr<<i<<' '<<j<<' '<<k<<' '<<need<<' '<<nx[j]<<' '<<id[j].size()<<'\n';
                        if(nx[k]>=need)
                        {
                            // cerr<<"# "<<k<<'\n';
                            // for(int i:id[k])    cerr<<i<<' '<<'\n';
                            // cerr<<'#'<<'\n';
                            for(int l=1;l<=need/3;l++)
                            {
                                int x=id[k].back();
                                id[k].pop_back();
                                int y=id[k].back();
                                id[k].pop_back();
                                int z=id[k].back();
                                id[k].pop_back();
                                nx[k]-=3;
                                an[++ans]={3,x,y,z};
                                // cerr<<"$"<<x<<' '<<y<<' '<<z<<'\n';
                                id[k+1].push_back(min(x,min(y,z)));
                                nx[k+1]++;
                            }
                            need=0;
                            for(int l=k+1;l<j;l++)
                            {
                                while(nx[l])
                                {
                                    int x=id[l].back();
                                    id[l].pop_back();
                                    int y=id[l].back();
                                    id[l].pop_back();
                                    int z=id[l].back();
                                    id[l].pop_back();
                                    nx[l]-=3;
                                    an[++ans]={3,x,y,z};
                                    id[l+1].push_back(min(x,min(y,z)));
                                    nx[l+1]++;
                                }
                            }
                            break;
                        }
                        else
                        {
                            need-=nx[k];
                            need*=3;
                        }
                        if(need>n)  break;
                    }
                    if(need)
                    {
                        ans=-1;
                        break;
                    }
                }
                for(int k=0;k<nx[j]/2;k++)
                {
                    an[++ans]={2,id[j][k],id[j][k+nx[j]/2],0};
                    id[j][k]=min(id[j][k],id[j][k+nx[j]/2]);
                }
                for(int k=0;k<nx[j]/2;k++)
                {
                    id[j].pop_back();
                }
                nx[j]/=2;
                // cerr<<"!"<<a[t].first.first<<' '<<a[t].first.second<<' '<<t<<'\n';
                while(t<=n && a[t].first==make_pair(i,j))
                {
                    // cerr<<"!"<<a[t].first.first<<' '<<a[t].first.second<<' '<<t<<'\n';
                    nx[j]++;
                    id[j].push_back(a[t].second);
                    t++;
                }
            }
            if(ans==-1)
            {
                break;
            }
        }
        if(ans==-1) cout<<"No\n";
        else
        {
            cout<<"Yes\n";
            for(int l=0;l<y;l++)
            {
                while(nx[l])
                {
                    int x=id[l].back();
                    id[l].pop_back();
                    int y=id[l].back();
                    id[l].pop_back();
                    int z=id[l].back();
                    id[l].pop_back();
                    nx[l]-=3;
                    an[++ans]={3,x,y,z};
                    id[l+1].push_back(min(x,min(y,z)));
                    nx[l+1]++;
                }
            }
            cout<<ans<<'\n';
            for(int i=1;i<=ans;i++)
            {
                cout<<an[i].n<<' ';
                cout<<an[i].a<<' '<<an[i].b<<' ';
                if(an[i].n==3)  cout<<an[i].c;
                cout<<'\n';
            }
        }
    }
    return 0;
}