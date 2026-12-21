#include<bits/stdc++.h>

#define ll long long
#define mk make_pair
#define fi first
#define se second

using namespace std;

#define gc getchar
inline int read(){
    int x=0,f=1;char c=getchar();
    for(;(c<'0'||c>'9');c=getchar()){if(c=='-')f=-1;}
    for(;(c>='0'&&c<='9');c=getchar())x=x*10+(c&15);
    return x*f;
}

const int mod=998244353;
int ksm(int x,ll y,int p=mod){
    int ans=1;y%=(p-1);
    for(int i=y;i;i>>=1,x=1ll*x*x%p)if(i&1)ans=1ll*ans*x%p;
    return ans%p;
}
int inv(int x,int p=mod){return ksm(x,p-2,p)%p;}
mt19937 rnd(time(0));
int randint(int l,int r){
    uniform_int_distribution<>dist(l,r);
    return dist(rnd);
}
void add(int &x,int v){x+=v;if(x>=mod)x-=mod;}
void Mod(int &x){if(x>=mod)x-=mod;}
int cmod(int x){if(x>=mod)x-=mod;return x;}

template<typename T>void cmax(T &x,T v){x=max(x,v);}
template<typename T>void cmin(T &x,T v){x=min(x,v);}

namespace BRUTE{

int s[300005],n;

void solve(){
    n=read();

    queue<int>q;
    q.push(0);vector<int>d(1<<n,-1);d[0]=0;
    vector<pair<int,int> >pre(1<<n);
    auto to=[&](int x,int i){
        int c=((x>>i)&1);int y=x;
        y^=(1<<i);
        for(int j=i-1;j>=0;j--)if(((x>>j)&1)==c){y^=(1<<j);break;}
        for(int j=i+1;j<n;j++)if(((x>>j)&1)==c){y^=(1<<j);break;}
        return y;
    };
    while(q.size()){
        int x=q.front();q.pop();
        for(int i=0;i<n;i++){
            int c=((x>>i)&1);int y=x;
            y^=(1<<i);
            for(int j=i-1;j>=0;j--)if(((x>>j)&1)==c){y^=(1<<j);break;}
            for(int j=i+1;j<n;j++)if(((x>>j)&1)==c){y^=(1<<j);break;}
            if(d[y]!=-1)continue;
            d[y]=d[x]+1,q.push(y),pre[y]=mk(x,i);
        }
    }

    // int mxd=0;
    // for(int s=0;s<(1<<n);s++)cmax(mxd,d[s]);
    // cerr<<"mxd = "<<mxd<<endl;
    // for(int s=0;s<(1<<n);s++)if(d[s]>=mxd){
    //     cout<<n<<endl;
    //     // cout<<"s = ";
    //     for(int i=0;i<n;i++)cout<<((s>>i)&1);puts("");
    // }

    for(int i=1;i<=n;i++){
        char c=gc();
        while(c!='0'&&c!='1')c=gc();
        if(c=='0')s[i]=0;
        else s[i]=1;
    }
    int T=0;
    for(int i=0;i<n;i++)if(s[i+1])T|=(1<<i);

    if(d[T]==-1)puts("-1");
    else{
        cout<<d[T]<<endl;
        vector<int>ans;
        while(T)ans.emplace_back(pre[T].se),T=pre[T].fi;
        // ans.emplace_back(2),ans.emplace_back(3);
        reverse(ans.begin(),ans.end());
        for(int x:ans)cout<<x+1<<" ";puts("");
        // int now=0;
        // for(int x:ans){
        //     now=to(now,x);
        //     for(int i=0;i<n;i++)cout<<(((now)>>i)&1);puts("");
        // }
    }
}

}

signed main(void){

// #ifndef ONLINE_JUDGE
//     freopen("in.txt","r",stdin);
// #endif

    // freopen("out.txt","w",stdout);
    int tt=read();while(tt--)BRUTE::solve();

    return 0;
}