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
const int N=100005;
int n;
char s[N];
void __INIT__(){}
void __SOLVE__(){
    scanf("%d",&n);
    int m=(n+1)>>1;
    printf("%d\n",m);
    for(int i=1;i<=m;i++) printf("%d %d\n",i,i+m-1);
    fflush(stdout);
    scanf("%s",s+1);
    if(s[1]=='1'){
        for(int i=1;i<m;i++){
            if(s[i+1]=='0'){
                printf("%d\n",i);
                return;
            }
        }
        printf("%d\n",m);
        return;
    }
    for(int i=2;i<=m;i++){
        if(s[i]=='1'){
            printf("%d\n",i+m-1);
            return;
        }
    }
    printf("%d\n",n);
}
int main(){
    int T=1;
    // scanf("%d",&T);
    __INIT__();
    while(T--) __SOLVE__();
    fflush(stdout);
    return 0;
}