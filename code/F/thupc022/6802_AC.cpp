#include<bits/stdc++.h>
using namespace std;
#define int long long
int ct[1001001];
vector<int>f[110][110];
int ff[110][110],a[1001001];
vector<pair<int,pair<int,int> > >as;
int n;
int bing(int x,int y,int z){
    if(x>y)swap(x,y);if(y>z)swap(y,z);
    if(x>y)swap(x,y);if(y>z)swap(y,z);
    if(x>y)swap(x,y);if(y>z)swap(y,z);
    as.push_back({x,{y,z}});
    return x;
}
void solve(){
    cin>>n;as.clear();
    for (int i=0;i<=70;i++)
    for (int j=0;j<=50;j++)
    f[i][j].clear(),ff[i][j]=0;
    for (int i=1;i<=n;i++){
        cin>>a[i];
    }
    int sum=0,xx=0,yy=0;
    for (int i=1;i<=n;i++){
        sum+=a[i];
    }
    int pre=sum;
    // cout<<sum<<"$$$\n";
    while(pre%2==0)pre/=2,xx++;
    while(pre%3==0)pre/=3,yy++;
    for (int i=1;i<=n;i++){
        int now=a[i],x=0,y=0;
        while(now%2==0)now/=2,x++;
        while(now%3==0)now/=3,y++;
        f[x][y].push_back(i);ff[x][y]++;
        if(pre!=now||xx<x||yy<y)return cout<<"No\n",void();
        
    }
    ff[xx][yy]--;
    // cout<<xx<<"!!!"<<yy<<"\n";
    for (int i=0;i<=xx;i++){
        for (int j=yy;j>=0;j--)
        if(ff[i][j]<0){
            if(!j)return cout<<"No\n",void();
            ff[i][j-1]+=ff[i][j]*3;ff[i][j]=0;
        }else if(ff[i][j]%2==1){
            if(!j)return cout<<"No\n",void(); 
            ff[i][j]++;ff[i][j-1]-=3;
        }
        // for (int j=0;j<=yy;j++)cout<<i<<" "<<j<<" "<<ff[i][j]<<"\n";
        for (int j=0;j<=yy;j++)
        if(i!=xx||j!=yy)
        while(f[i][j].size()>ff[i][j]){
            int x=f[i][j].back();f[i][j].pop_back();
            int y=f[i][j].back();f[i][j].pop_back();
            int z=f[i][j].back();f[i][j].pop_back();
            f[i][j+1].push_back(bing(x,y,z));
        }
        if(i==xx)break;
        for (int j=0;j<=yy;j++)
        while(f[i][j].size()){
            int x=f[i][j].back();f[i][j].pop_back();
            int y=f[i][j].back();f[i][j].pop_back();
            if(x>y)swap(x,y);
            as.push_back({0,{x,y}});
            f[i+1][j].push_back(x);ff[i+1][j]++;
        }
    }
    cout<<"Yes\n";
    cout<<as.size()<<"\n";
    for (auto i:as)
    if(i.first==0){
        cout<<2<<" "<<i.second.first<<" "<<i.second.second<<"\n";
    }else{
        cout<<3<<" "<<i.first<<" "<<i.second.first<<" "<<i.second.second<<"\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--)solve();
}