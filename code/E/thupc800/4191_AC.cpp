#include<bits/stdc++.h>
// #pragma GCC optimize(2,3,"inline","Ofast","unroll-loops","no-stack-protector")
// #pragma GCC target("mmx,sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,avx2,popcnt,tune=native")
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include<ext/pb_ds/hash_policy.hpp>
//#include<ext/pb_ds/priority_queue.hpp>
using namespace std;
#define ll long long
// #define int ll
// #define ul unsigned
#define ull unsigned ll
#define db double
#define ldb long db
#define mp make_pair
#define fi first
#define se second
#define pii pair<int,int>
#define pbI push_back
#define inf 1000000000
#define mdI int mid=(l+r)>>1
#define lowbit(x) ((x)&(-(x)))//这要()
#define ppc(x) __builtin_popcount(x)
#define rep(a,b,c) for(signed a=b;a<=c;a++)
#define vep(a,b,c) for(signed a=b;a>=c;a--)
#define gint __int128_t//CF用不了,换名字了,用gint会慢
#define MOD 1000000007//998244353
#define MAXN 200020
#define gc() getchar()//getchar_unlocked()
int qread(){
    char o=gc();int f=1,x=0;
    for(;!isdigit(o);o=gc())if(o=='-')f=-1;
    for(;isdigit(o);o=gc())x=x*10+o-'0';
    return f*x;
}
void chmi(int &x,int y){x=min(x,y);}
void chmx(int &x,int y){x=max(x,y);}
void chmd(int &x,int y){x=x+y;if(x>=MOD)x-=MOD;}
// void chmd(ll&x,ll y){x=x+y;if(x>=MOD)x-=MOD;}
ll qp(ll a,ll b,ll p=MOD){ll bs=a,rs=1;while(b){if(b&1)rs=rs*bs%p;bs=bs*bs%p;b>>=1;}return rs;}
int FL;
void zini(){FL=clock();}
void zeit(){cerr<<(clock()-FL)*1.0/CLOCKS_PER_SEC<<endl;}
bool FLA;
int n;
char s[MAXN];
bool FLB;
signed main(){
    cerr<<((&FLB)-(&FLA))/1024.0/1024<<endl;
    cin>>n;
    int len=n/2;
    cout<<n-n/2<<endl;
    // fflush(stdout);
    rep(i,1,n-n/2){
        printf("%d %d\n",i,i+len-1);
        // fflush(stdout);
    }
    fflush(stdout);
    scanf("%s",s+1);
    if(s[1]=='1'){
        rep(j,1,n-n/2+1){
            if(s[j]!='1'){
                cout<<j-1<<endl;
                fflush(stdout);
                return 0;
            }
        }
    }
    else{
        rep(j,1,n-n/2){
            if(s[j]=='1'){
                cout<<j+len-1<<endl;
                fflush(stdout);
                return 0;
            }
        }
    }
    cout<<n<<endl;
    fflush(stdout);
}
/*
至少也是ceil(n/2)个区间，要求端点不能重复
15 26 37 48

14 25 36 47
14 25 36 47 58
*/