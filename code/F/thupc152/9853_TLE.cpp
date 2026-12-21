#include<bits/stdc++.h>
using namespace std;
#define int long long
typedef __int128_t i128;
const int N=2e5+5,M=666,K=66,L=46;
int T,n,a[N],tot,A,B,id[K][L],tms;
i128 f[K][L],g[K][L],h[K][L],p[K][L],q[K][L],w[K][L];
map<int,int>mp,vis;
vector<int>key,v[M];
inline void calc(int x){
    if(vis.count(x))return;
    key.push_back(x),vis[x]=1;
    if(x%2==0)calc(x/2);
    if(x%3==0)calc(x/3);
}
inline i128 div(i128 x,i128 y){
    return x>=0?(x+y-1)/y:x/y;
}
inline bool solve(int val,int cnt){
    memset(f,0,sizeof f),memset(g,0,sizeof g),memset(h,0,sizeof h);
    memset(p,0,sizeof p),memset(q,0,sizeof q),memset(w,0,sizeof w),memset(id,0,sizeof id);
    int x=tot;A=B=0;
    while(x%2==0)A++,x/=2;
    while(x%3==0)B++,x/=3;
    for(int k=0;k<key.size();k++){
        int r=tot/key[k],aa=0,bb=0;
        while(r%2==0)aa++,r/=2;
        while(r%3==0)bb++,r/=3;
        if(r!=1)return false;
        id[aa][bb]=k+1;
    }
    for(auto [x,cnt]:mp){
        if(tot%x)return false;
        int r=tot/x,aa=0,bb=0;
        while(r%2==0)aa++,r/=2;
        while(r%3==0)bb++,r/=3;
        if(r!=1)return false;
        f[aa][bb]+=cnt;   
    }
    for(int d=A+B;d;d--){
        for(int i=max(0ll,d-B);i<=min(A,d);i++){
            int j=d-i;i128 c=f[i][j];
            if(i&&j)g[i][j]=-c,h[i][j]=c;
            else if(i){
                if(c%2)return false;
                g[i][j]=c/2;
            }else{
                if(c%3)return false;
                h[i][j]=c/3;
            }
            if(i)f[i-1][j]+=g[i][j];
            if(j)f[i][j-1]+=h[i][j];
        }
    }
    if(f[0][0]!=1)return false;
    for(int i=0;i<A;i++)for(int j=0;j<=B;j++)p[i][j]=g[i+1][j];
    for(int i=0;i<=A;i++)for(int j=0;j<B;j++)q[i][j]=h[i][j+1];
    if(A&&B){
        for(int i=0;i<A;i++){
            i128 need=div(-p[i][B],(i128)3);
            for(int j=B-1;j>=0;j--){
                i128 low=(i?2*w[i-1][j]:0)-q[i][j];
                w[i][j]=max(low,need);
                if(j)need=div(w[i][j]-p[i][j],(i128)3);
                else if(w[i][j]>p[i][j])return false;
            }
        }
        for(int j=0;j<B;j++)
            if(q[A][j]-2*w[A-1][j]<0)return false;
    }
    memset(g,0,sizeof g);
    memset(h,0,sizeof h);
    for(int i=1;i<=A;i++){
        for(int j=0;j<=B;j++){
            i128 qwq=p[i-1][j]+(j?3*w[i-1][j-1]:0)-(j<B?w[i-1][j]:0);
            if(qwq<0||qwq>n)return false;g[i][j]=qwq;
        }
    }
    for(int i=0;i<=A;i++){
        for(int j=1;j<=B;j++){
            i128 qwq=q[i][j-1]-(i?2*w[i-1][j-1]:0)+(i<A?w[i][j-1]:0);
            if(qwq<0||qwq>n)return false;h[i][j]=qwq;
        }
    }
    memset(f,0,sizeof f);
    for(auto [x,cnt]:mp){
        int r=tot/x,aa=0,bb=0;
        while(r%2==0)aa++,r/=2;
        while(r%3==0)bb++,r/=3;
        f[aa][bb]+=cnt;
    }
    tms=0;i128 red=0;
    for(int d=A+B;d;d--){
        for(int i=max(0ll,d-B);i<=min(A,d);i++){int j=d-i;
            if(f[i][j]!=2*g[i][j]+3*h[i][j])return false;
            tms+=(int)(g[i][j]+h[i][j]);
            red+=g[i][j]+2*h[i][j];
            if(i)f[i-1][j]+=g[i][j];
            if(j)f[i][j-1]+=h[i][j];
        }
    }
    return f[0][0]==1&&red==n-1&&tms>=1&&tms<=n-1;
}
inline void print(int val,int cnt){
    for(int d=A+B;d;d--){
        for(int i=max(0ll,d-B);i<=min(A,d);i++){
            int j=d-i,x=id[i][j],t=(int)g[i][j];
            while(t--){
                int x1=v[x].back();v[x].pop_back();
                int x2=v[x].back();v[x].pop_back();
                int mn=min(x1,x2);cout<<2<<' '<<x1<<' '<<x2<<'\n';
                v[id[i-1][j]].push_back(mn);
            }t=(int)h[i][j];
            while(t--){
                int x1=v[x].back();v[x].pop_back();
                int x2=v[x].back();v[x].pop_back();
                int x3=v[x].back();v[x].pop_back();
                int mn=min(x1,min(x2,x3));cout<<3<<' '<<x1<<' '<<x2<<' '<<x3<<'\n';
                v[id[i][j-1]].push_back(mn);
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--){
        cin>>n;tot=0;mp.clear(),vis.clear(),key.clear();
        for(int i=0;i<M;i++)v[i].clear();
        for(int i=1;i<=n;i++)cin>>a[i],tot+=a[i],mp[a[i]]++;
        calc(tot),sort(key.begin(),key.end());
        if(!solve(tot,1)){cout<<"No\n";continue;}
        for(int i=1;i<=n;i++){
            int qwq=lower_bound(key.begin(),key.end(),a[i])-key.begin()+1;
            v[qwq].push_back(i);
        }
        cout<<"Yes\n"<<tms<<'\n';
        print(tot,1);
    }
    return 0;
}