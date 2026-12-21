#include<iostream>
#include<ctime>
#define file(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define rep(i,l,r) for(int i=l,lim=r;i<=lim;i++)
#define dep(i,r,l) for(int i=r,lim=l;i>=lim;i--)
#define crep(i,l,r) for(int i=l;i<=r;i++)
#define cdep(i,r,l) for(int i=r;i>=l;i--)
#ifdef SAYHERE
#define gc getchar()
#else 
#define gc getchar_unlocked()
#endif
bool _st;
constexpr int N=100005;
time_t st;
template<typename T=int>T rd(){
    T x=0,f=1;
    char c=gc;
    for(;!isdigit(c);c=gc)f=c==45?-1:f;
    for(;isdigit(c);c=gc)x=x*10+c-48;
    return x*f;
}
long obuf[23],top0;
template<typename T>void print(T x){
    if(x<0)x=-x,putchar(45);
    do obuf[top0++]=x%10,x/=10;while(x);
    while(top0)putchar(obuf[--top0]+48);
}
using namespace std;
using pii=pair<int,int>;
using ll=long long;
int tt=1;
int n;
int a[N];
int l[N],r[N];
void solve(){
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    rep(i,1,m){
        cout<<i<<' '<<i+m-1<<endl;
    }
    int L=0,R=0;
    rep(i,1,m){
        char c;l[i]=i,r[i]=i+m-1;
        cin>>c;
        if(c=='1')R=i;
        if(c=='1'&&L==0)L=i;
    }
    if(L==0&&R==0){
        cout<<n<<endl;
    }
    else if(L!=1)cout<<r[L]<<endl;
    else cout<<R<<endl;
}
bool _ed;
signed main(){
    #ifndef NATSU
    //file("1");
    #endif
    st=clock();
    // tt=rd();
    while(tt--)solve();
    #ifdef SAYHERE
    cerr<<"\ntime:"<<(clock()-st)<<"ms\n";
    cerr<<"memory:"<<(&_ed-&_st)/1048576.0<<"mb";
    #endif
    return 0;
}