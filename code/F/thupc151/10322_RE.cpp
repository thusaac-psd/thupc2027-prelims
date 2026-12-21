#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
using ll=long long;
void solve(){
    int n;
    cin>>n;
    vector<ll>a(n);
    ll u=0;
    for(int i=0;i<n;++i){
        cin>>a[i];
        u+=a[i];
    }
    int h=0,w=0;
    while(u%2==0){
        u/=2;
        ++h;
    }
    while(u%3==0){
        u/=3;
        ++w;
    }
    int sz=(h+2)*(w+2);
    vector<int>b(sz,0),c(sz,0),e(sz,0);
    vector<int>d;
    d.reserve(n);
    struct F{int v[4];};
    vector<F>g;
    g.reserve(4*n);
    bool ok=true;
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
            continue;
        }
        int idx=j*(w+1)+k;
        if(c[idx]==0)b[idx]=d.size();
        d.push_back(i+1);
        c[idx]++;
    }
    auto r=[&](int i,int j,int k){
        int idx=i*(w+1)+j;
        int s=b[idx]+c[idx]-k;
        int o[4]={k,0,0,0};
        int v[4];
        for(int x=1;x<=k;++x){
            v[x-1]=d[s+k-x];
            c[idx]--;
        }
        int mn=v[0],mi=0;
        for(int x=1;x<k;++x){
            if(v[x]<mn){
                mn=v[x];
                mi=x;
            }
        }
        o[1]=mi+1;
        F f;
        for(int x=0;x<4;++x)f.v[x]=o[x];
        g.push_back(f);
        int ti=i+(k==2?1:0);
        int tj=j+(k==3?1:0);
        int tidx=ti*(w+1)+tj;
        if(c[tidx]==0)b[tidx]=d.size();
        d.push_back(mn);
        c[tidx]++;
    };
    vector<int>pa(w+2),ne(w+2);
    for(int i=0;i<h&&ok;++i){
        fill(pa.begin(),pa.end(),0);
        fill(ne.begin(),ne.end(),0);
        for(int j=0;j<w;++j){
            pa[j+1]=(pa[j]+c[i*(w+1)+j])%2;
        }
        if(pa[w+1]){
            ok=false;
            break;
        }
        for(int j=w;j>=0;--j){
            ll lo=max(0LL,3LL*ne[j+1]-(ll)c[i*(w+1)+j]);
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
            while(!e[i*(w+1)+j]){
                r(i,j,2);
            }
        }
    }
    for(int j=0;j<w&&ok;++j){
        int idx=h*(w+1)+j;
        if(c[idx]%3){
            ok=false;
        }else{
            while(!e[idx]){
                r(h,j,3);
            }
        }
    }
    if(!ok||c[h*(w+1)+w]!=1){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n"<<g.size()<<'\n';
    for(int i=0;i<(int)g.size();++i){
        cout<<g[i].v[0];
        for(int j=1;j<=g[i].v[0];++j){
            cout<<' '<<g[i].v[j];
        }
        cout<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if(cin>>t){
        while(t--){
            solve();
        }
    }
    return 0;
}