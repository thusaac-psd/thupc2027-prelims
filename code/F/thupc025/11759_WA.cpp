#include <bits/stdc++.h>
using namespace std;
#define N 200005
typedef long long ll;
int n,l[N],r[N],mxl,mxr;ll a[N],mn;
vector<int>k[66][40];
vector<vector<int>>ans;
inline void solve(){
    cin>>n;mn=2e18;for(int i=1;i<=n;i++)cin>>a[i],mn=min(mn,a[i]);
    ans.clear();for(int i=0;i<=64;i++)for(int j=0;j<=39;j++)k[i][j].clear();
    for(int i=1;i<=n;i++){if(a[i]%mn)return cout<<"No\n",void();a[i]/=mn;}
    for(int i=1;i<=n;i++)l[i]=r[i]=0;mxl=mxr=0;
    for(int i=1;i<=n;i++){
        while(a[i]%2==0)a[i]/=2,l[i]++;
        while(a[i]%3==0)a[i]/=3,r[i]++;
        if(a[i]>1)return cout<<"No\n",void();
        mxl=max(mxl,l[i]);mxr=max(mxr,r[i]);
    }
    for(int i=1;i<=n;i++)k[l[i]][r[i]].push_back(i);
    for(int L=0;L<=mxl;L++){
        for(int R=0;R<mxr;R++){
            if((int)k[L][R].size()%3==1)return cout<<"No\n",void();
            if((int)k[L][R].size()%3==2){
                if(L==mxl)return cout<<"No\n",void();
                vector<int>g;g.push_back(k[L][R].back());
                k[L][R].pop_back();g.push_back(k[L][R].back());
                k[L][R].pop_back();ans.push_back(g);
                k[L+1][R].push_back(min(g[0],g[1]));
            }
            sort(k[L][R].begin(),k[L][R].end());
            for(int i=1;i<=(int)k[L][R].size()/3;i++){
                vector<int>g;
                for(int j=(i-1)*3;j<i*3;j++)g.push_back(k[L][R][j]);
                ans.push_back(g);k[L][R+1].push_back(k[L][R][(i-1)*3]);
            }
        }
        if(L<mxl){
            if((int)k[L][mxr].size()%2)return cout<<"No\n",void();
            sort(k[L][mxr].begin(),k[L][mxr].end());
            for(int i=1;i<=(int)k[L][mxr].size()/2;i++){
                vector<int>g;
                for(int j=(i-1)*2;j<i*2;j++)g.push_back(k[L][mxr][j]);
                ans.push_back(g);k[L+1][mxr].push_back(k[L][mxr][(i-1)*2]);
            }
        }
    }
    if((int)k[mxl][mxr].size()%2 && (int)k[mxl][mxr].size()%3)return cout<<"No\n",void();
    if((int)k[mxl][mxr].size()%2==0){
        for(int i=1;i<=(int)k[mxl][mxr].size()/2;i++){
            vector<int>g;
            for(int j=(i-1)*2;j<i*2;j++)g.push_back(k[mxl][mxr][j]);
            ans.push_back(g);
        }
    }
    if((int)k[mxl][mxr].size()%3==0){
        for(int i=1;i<=(int)k[mxl][mxr].size()/3;i++){
            vector<int>g;
            for(int j=(i-1)*3;j<i*3;j++)g.push_back(k[mxl][mxr][j]);
            ans.push_back(g);
        }
    }
    cout<<"Yes\n"<<ans.size()<<'\n';
    for(vector<int>&v:ans){
        cout<<v.size()<<' ';sort(v.begin(),v.end());
        for(int x:v)cout<<x<<' ';cout<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int T;cin>>T;while(T--)solve();
    return 0;
}