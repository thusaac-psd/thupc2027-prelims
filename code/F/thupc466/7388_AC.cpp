#include<bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<ll,int> pli;
typedef pair<int,ll> pil;
typedef pair<ll,ll> pll;
template<typename T>
void chkmin(T &x,const T &y){x=min(x,y);}
template<typename T>
void chkmax(T &x,const T &y){x=max(x,y);}
const int inf=0x3f3f3f3f;
const ll infll=0x3f3f3f3f3f3f3f3f;
const int MOD=998244353;
void add(int &x,int y){
    x+=y;
    if(x>=MOD) x-=MOD;
}
int add2(int x,int y){
    add(x,y);
    return x;
}
int qpow(int a,ll b){
    int mul=1;
    for(;b;b>>=1,a=(ll)a*a%MOD) if(b&1) mul=(ll)mul*a%MOD;
    return mul;
}
const int N=200005;
int n;
ll a[N];
ll cnt[70][70],d[70][70],r[70][70];
vector<int> pos[70][70];
ll reduce(ll x){
    while(!(x&1)) x>>=1;
    while(x%3==0) x/=3;
    return x;
}
pii factor(ll x){
    int a=0,b=0;
    while(!(x&1)) x>>=1,a++;
    while(x%3==0) x/=3,b++;
    return {a,b};
}
void __INIT__(){}
void __SOLVE__(){
    scanf("%d",&n);
    ll s=0;
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]),s+=a[i];
    ll rst=reduce(s);
    for(int i=1;i<=n;i++) if(reduce(a[i])!=rst){
        printf("No\n");
        return;
    }
    memset(cnt,0,sizeof(cnt));
    memset(d,0,sizeof(d));
    memset(r,0,sizeof(r));
    auto [h,w]=factor(s);
    cnt[h][w]--;
    // printf("h=%d w=%d\n",h,w);
    for(int i=0;i<=h;i++) for(int j=0;j<=w;j++) pos[i][j].clear();
    for(int i=1;i<=n;i++){
        auto [x,y]=factor(a[i]);
        cnt[x][y]++;
        pos[x][y].pb(i);
    }
    // for(int i=0;i<=h;i++){
    //     for(int j=0;j<=w;j++) printf("%d ",cnt[i][j]);
    //     printf("\n");
    // }
    // printf("---\n");
    for(int i=w;i>0;i--){
        for(int j=0;j<h;j++){
            if(cnt[j][i]<0) cnt[j][i-1]+=3*cnt[j][i],r[j][i-1]=-cnt[j][i];
            else cnt[j+1][i]+=(cnt[j][i]+1)>>1,d[j][i]=(cnt[j][i]+1)>>1,cnt[j][i-1]-=3*(cnt[j][i]&1),r[j][i-1]=(cnt[j][i]&1);
        }
        if(cnt[h][i]>0){
            printf("No\n");
            return;
        }
        cnt[h][i-1]+=3*cnt[h][i],r[h][i-1]=-cnt[h][i];
        // for(int i=0;i<=h;i++){
        //     for(int j=0;j<=w;j++) printf("%d ",cnt[i][j]);
        //     printf("\n");
        // }
        // printf("---\n");
    }
    for(int j=h;j>0;j--){
        if(cnt[j][0]>0){
            printf("No\n");
            return;
        }
        cnt[j-1][0]+=cnt[j][0]<<1,d[j-1][0]=-cnt[j][0];
    }
    if(cnt[0][0]!=0){
        printf("No\n");
        return;
    }
    printf("Yes\n");
    int ops=0;
    for(int i=0;i<=h;i++) for(int j=0;j<=w;j++) ops+=r[i][j]+d[i][j];
    printf("%d\n",ops);
    for(int i=0;i<=h;i++){
        for(int j=0;j<=w;j++){
            for(int k=1;k<=d[i][j];k++){
                int a=pos[i][j][(k<<1)-2],b=pos[i][j][(k<<1)-1];
                if(a<b) printf("2 %d %d\n",a,b),pos[i+1][j].pb(a);
                else printf("2 %d %d\n",b,a),pos[i+1][j].pb(b);
            }
            for(int k=1;k<=r[i][j];k++){
                int a=pos[i][j][(d[i][j]<<1)+k*3-3],b=pos[i][j][(d[i][j]<<1)+k*3-2],c=pos[i][j][(d[i][j]<<1)+k*3-1];
                if(a>b) swap(a,b);
                if(b>c) swap(b,c);
                if(a>b) swap(a,b);
                pos[i][j+1].pb(a);
                printf("3 %d %d %d\n",a,b,c);
            }
        }
    }
}
int main(){
    int T=1;
    scanf("%d",&T);
    __INIT__();
    while(T--) __SOLVE__();
    return 0;
}