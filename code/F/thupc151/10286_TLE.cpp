#include<algorithm>
#include<iostream>
#include<cstring>
using namespace std;
using ll=long long;
const int M=500005;
int a[M],b[1005][1005],c[1005][1005],d[M],e[1005][1005];
struct F{int v[4];}g[M];
int n,h,w,p,q;
bool ok;
void r(int i,int j,int k){
    int s=b[i][j]+c[i][j]-k,o[4]={k,0,0,0},v[4];
    for(int x=1;x<=k;++x){
        v[x-1]=d[s+k-x];
        c[i][j]--;
    }
    int mn=v[0],mi=0;
    for(int x=1;x<k;++x){
        if(v[x]<mn){
            mn=v[x];
            mi=x;
        }
    }
    o[1]=mi+1;
    for(int x=0;x<4;++x){
        g[q].v[x]=o[x];
    }
    q++;
    int ti=i+(k==2?1:0),tj=j+(k==3?1:0);
    if(c[ti][tj]==0){
        b[ti][tj]=p;
    }
    d[p++]=mn;
    c[ti][tj]++;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t--){
        cin>>n;
        ll u=0;
        for(int i=0;i<n;i++){
            cin>>a[i];
            u+=a[i];
        }
        h=0;
        w=0;
        while(u%2==0){
            u/=2;
            ++h;
        }
        while(u%3==0){
            u/=3;
            ++w;
        }
        memset(c,0,sizeof(c));
        memset(e,0,sizeof(e));
        p=0;
        q=0;
        ok=true;
        for(int i=0;i<n;++i){
            ll x=a[i];
            int j=0,k=0;
            while(x%2==0){
                x/=2;
                ++j;
            }
            while(x%3==0){
                x/=3;
                ++k;
            }
            if(x!=u||j>h||k>w){
                ok=false;
            }else{
                if(c[j][k]==0){
                    b[j][k]=p;
                }
                d[p++]=i+1;
                c[j][k]++;
            }
        }
        for(int i=0;i<h&&ok;++i){
            int pa[1005]={0},ne[1005]={0};
            for(int j=0;j<w;++j){
                pa[j+1]=(pa[j]+c[i][j])%2;
            }
            if(pa[w+1]){
                ok=false;
                break;
            }
            for(int j=w;j>=0;--j){
                ll lo=max(0LL,3LL*ne[j+1]-(ll)c[i][j]);
                lo+=(lo%2!=pa[j]);
                if(lo>n){
                    ok=false;
                    break;
                }
                ne[j]=(int)lo;
            }
            if(!ok||ne[0]){
                ok=false;
                break;
            }
            for(int j=0;j<w;++j){
                for(int z=0;z<ne[j+1];++z){
                    r(i,j,3);
                }
                while(!e[i][j]){
                    r(i,j,2);
                }
            }
        }
        for(int j=0;j<w&&ok;++j){
            if(c[h][j]%3){
                ok=false;
            }else{
                while(!e[h][j]){
                    r(h,j,3);
                }
            }
        }
        if(!ok||c[h][w]!=1){
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n"<<q<<'\n';
        for(int i=0;i<q;++i){
            cout<<g[i].v[0];
            for(int j=1;j<=g[i].v[0];++j){
                cout<<' '<<g[i].v[j];
            }
            cout<<'\n';
        }
    }
}