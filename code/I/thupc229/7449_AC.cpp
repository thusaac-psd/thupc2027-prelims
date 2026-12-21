#include<bits/stdc++.h>
#define int i128
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x);
namespace FastIO{
    char buf[1<<21],*p1=buf,*p2=buf;
#define getchar() (p1==p2&&(p1=buf,p2=(p1+fread(buf,1,1<<21,stdin)))==p1?EOF:*p1++)
    template<typename T>inline T read(){T x=0,w=0;char ch=getchar();while(ch<'0'||ch>'9') w|=(ch=='-'),ch=getchar();while('0'<=ch&&ch<='9') x=x*10+(ch^'0'),ch=getchar();return w?-x:x;}
    template<typename T>inline void write(T x){if(!x) return;write<T>(x/10),putchar((x%10)^'0');}
    template<typename T>inline void print(T x){if(x>0) write<T>(x);else if(x<0) putchar('-'),write<T>(-x);else putchar('0');}
    template<typename T>inline void print(T x,char en){print<T>(x),putchar(en);}
    inline string read(){static char bufc[1<<21];int len=0;char c=getchar();while(c==' '||c=='\n'||c=='\r') c=getchar();while(c!=' '&&c!='\n'&&c!='\r'&&c!=EOF) bufc[len++]=c,c=getchar();bufc[len]='\0';return string(bufc);}
};using namespace FastIO;
pii p[3],q[3];
pii operator +(pii x1,pii x2){
    return {x1.fi+x2.fi,x1.sc+x2.sc};
}
pii operator -(pii x1,pii x2){
    return {x1.fi-x2.fi,x1.sc-x2.sc};
}
int exgcd(int &x,int &y,int a,int b){//ax+by=gcd(a,b)
    if(!b) return x=1,y=0,a;
    int d=exgcd(x,y,b,a%b),t=x;
    x=y,y=t-(a/b)*y;
    return d;
}
void solve(){
    for(int i=0;i<3;i++) p[i]={read<int>(),read<int>()};
    for(int i=0;i<3;i++) q[i]={read<int>(),read<int>()};
    pii d1=p[1]-p[0],d2=p[2]-p[0],dx1=q[1]-q[0],dx2=q[2]-q[0],d=q[0]-p[0];
    bool flg=0;
    flg|=(d1==dx1&&d2==dx2);
    flg|=((pii){0,0}-d2==dx1&&(pii){0,0}-d1==dx2);
    flg|=(d2-d1==dx1&&d2==dx2);
    flg|=(d1==dx1&&d1-d2==dx2);
    flg|=((pii){0,0}-d2==dx1&&d1-d2==dx2);
    flg|=(d2-d1==dx1&&(pii){0,0}-d1==dx2);
    if(!flg) return cout<<"No"<<endl,void();
    pii val=d1+d2,tmp=d1+d1-d2;
    int x,y;
    int g=exgcd(x,y,val.fi,tmp.fi),k=d.fi/g;
    // cerr<<x*val.fi<<" "<<y*val.sc<<" "<<d.fi<<" "<<g<<endl;
    if(d.fi%g) return cout<<"No"<<endl,void();
    x*=k,y*=k;
    // cerr<<(d.sc-val.sc*x-tmp.sc*y)<<"%"<<(val.sc*tmp.fi-val.fi*tmp.sc)/g<<" "<<g<<" "<<(d.sc-val.sc*x-tmp.sc*y)%((val.sc*tmp.fi-val.fi*tmp.sc)/g)<<endl;
    if((d.sc-val.sc*x-tmp.sc*y)%((val.sc*tmp.fi-val.fi*tmp.sc)/g)) return cout<<"No"<<endl,void();
    cout<<"Yes"<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=read<int>();
    while(t--) solve();
    return 0;
}
/*
Samples
input:

output:

THINGS TODO:
检查freopen，尤其是后缀名
检查空间
检查调试语句是否全部注释
*/