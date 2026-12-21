#include <bits/stdc++.h>
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Rev(i,a,b) for(int i=a;i>=b;i--)
using namespace std;

constexpr int N=2e5+5;

using ll = long long;

ll n,val[N];
vector<int> lis[64][64];
vector<tuple<int,int,int>> ans;

void DO2(int x,int y)
{
    assert(lis[x][y].size()>=2u);
    int u=lis[x][y].back(); lis[x][y].pop_back();
    int v=lis[x][y].back(); lis[x][y].pop_back();
    ans.emplace_back(0,u,v);
    lis[x][y-1].push_back(min(u,v));
}

void DO3(int x,int y)
{
    assert(lis[x][y].size()>=3u);
    int u=lis[x][y].back(); lis[x][y].pop_back();
    int v=lis[x][y].back(); lis[x][y].pop_back();
    int w=lis[x][y].back(); lis[x][y].pop_back();
    ans.emplace_back(u,v,w);
    lis[x-1][y].push_back(min({u,v,w}));
}

int S(int x,int y)
{
    return lis[x][y].size();
}

void Mian()
{
    For(i,0,63) For(j,0,63) lis[i][j].clear();
    ans.clear();

    cin>>n; ll sum=0;
    For(i,1,n) cin>>val[i], sum+=val[i];

    For(i,1,n) {
        if(sum%val[i]!=0) {
            cout<<"No\n";
            return;
        }
        ll t=sum/val[i];
        int x=0,y=0;
        while(t%3==0) t/=3, x++;
        while(t%2==0) t/=2, y++;
        if(t!=1) {
            cout<<"No\n";
            return;
        }
        lis[x][y].push_back(i);
    }

    Rev(y,63,1) {
        For(x,0,63) {
            while(S(x,y)%2==1) {
                int found=0;
                For(i,x+1,63) {
                    if(S(i,y)>=3){
                        DO3(i,y);
                        found=1;
                        break;
                    }
                }
                if(!found) {
                    cout<<"No\n";
                    return;
                }
            }
            while(S(x,y)>0) DO2(x,y);
        }
    }

    Rev(x,63,1) {
        if(S(x,0)%3!=0) {
            cout<<"No\n";
            return;
        }
        while(S(x,0)>0) DO3(x,0);
    }

    assert(S(0,0)==1);

    cout<<"Yes\n";
    cout<<ans.size()<<'\n';
    for(auto [u,v,w]:ans){
        if(u==0) cout<<"2 "<<v<<' '<<w<<'\n';
        else cout<<"3 "<<u<<' '<<v<<' '<<w<<'\n';
    }
}

int main()
{
    // freopen("1.in", "r", stdin);
    ios::sync_with_stdio(0); cin.tie(0);

    int T=1;
    cin>>T;
    while(T--) Mian();
    return 0;
}