#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
typedef long long ll;
const int MAXN=2e5+5;
int n;
ll a[MAXN];
struct Val{
    int n2,n3;
    ll m;
}b[MAXN];
Val fj(ll x){
    Val v={0,0,0};
    while(x%2==0){
        v.n2++;
        x/=2;
    }
    while(x%3==0){
        v.n3++;
        x/=3;
    }
    v.m=x;
    return v;
}
int vv[65][40];
struct CZ{
    int op,x,y,z;
};
void Do(int tt){
    vector<int>bh[65][40];
    vector<CZ>cz;
    memset(vv,0,sizeof vv);
    cin>>n;
    ll sm=0;
    rep(i,1,n){
        cin>>a[i];
        sm+=a[i];
    }
    rep(i,1,n){
        if(sm%a[i]!=0){
            cout<<"No\n";
            return;
        }
        b[i]=fj(a[i]);
        if(b[i].m!=b[1].m){
            cout<<"No\n";
            return;
        }
        vv[b[i].n2][b[i].n3]++;
        bh[b[i].n2][b[i].n3].push_back(i);
    }
    Val vs=fj(sm);
    if(vs.m!=b[1].m){
        cout<<"No\n";
        return;
    }
    int p=vs.n2,q=vs.n3;
    vector<pair<int,pair<int,int>>>vec;
    rep(i,0,p){
        rep(j,0,q){
            vec.push_back({i+j,{i,j}});
        }
    }
    sort(vec.begin(),vec.end());
    for(auto vvv:vec){
        int x=vvv.second.first,y=vvv.second.second;
        sort(bh[x][y].begin(),bh[x][y].end());
        if(!vv[x][y]){
            continue;
        }
        if(x<p){
            if(vv[x][y]==1){
                cout<<"No\n";
                return;
            }
            vv[x][y+1]+=vv[x][y]%2;
            if(y==q&&vv[x][y]%2){
                cout<<"No\n";
                return;
            }
            if(vv[x][y]&1){
                cz.push_back({3,bh[x][y][0],bh[x][y][1],bh[x][y][2]});
                bh[x][y+1].push_back(bh[x][y][0]);
            }
            vv[x+1][y]+=(vv[x][y]-3*(vv[x][y]%2))/2;
            rep(j,(vv[x][y]&1?3:0),(int)bh[x][y].size()-1){
                cz.push_back({2,bh[x][y][j],bh[x][y][j+1]});
                bh[x+1][y].push_back(bh[x][y][j]);
                j++;
            }            
        }else if(y<q){
            if(vv[x][y]%3!=0){
                cout<<"No\n";
                return;
            }
            vv[x][y+1]+=vv[x][y]/3;
            rep(j,0,(int)bh[x][y].size()-1){
                cz.push_back({3,bh[x][y][j],bh[x][y][j+1],bh[x][y][j+2]});
                bh[x][y+1].push_back({bh[x][y][j]});
                j+=2;
            }
        }
    }
    if(vv[p][q]!=1){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    cout<<cz.size()<<"\n";
    for(auto c:cz){
        cout<<c.op<<" ";
        if(c.op==2){
            cout<<c.x<<" "<<c.y<<"\n";
        }else{
            cout<<c.x<<" "<<c.y<<" "<<c.z<<"\n";
        }
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    rep(i,1,T){
        Do(i);
    }
    return 0;
}