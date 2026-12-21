#include <bits/stdc++.h>
// #include <atcoder/all>
#define int long long 
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define endl "\n"
#define pc putchar
#define Yes cout<<"Yes"<<endl
#define No cout<<"No"<<endl
using namespace std;
// using namespace atcoder;
char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
template <typename T> inline bool read(T &x){
    x=0;int f=1;char c=gc();
    for(;c!=EOF&&!isdigit(c);c=gc())if(c=='-')f=-1;
    if(c==EOF)return 0;
    for(;c!=EOF&&c>='0'&&c<='9';c=gc())x=(x<<1)+(x<<3)+(c^48);
    x*=f;return 1;
}
template <typename T,typename ...Targs>
inline bool read(T &x,Targs& ...args){return read(x)&&read(args...);}
template <typename T> void print(T x){
    if(x<0)pc('-'),x=-x;
    if(x>=10)print(x/10);
    pc(x%10+'0');
}
int x[4],y[4],xx[4],yy[4];
struct node{
    int x,y;
}a[4],b[4];
bool cmp(node a,node b){
    if(a.x!=b.x)
        return a.x<b.x;
    return a.y<b.y;
}
bool chk(){
    for(int i=1;i<=3;i++){
        int j=i%3+1;
        a[i]={x[j]-x[i],y[j]-y[i]};
        b[i]={xx[j]-xx[i],yy[j]-yy[i]};
    }
    sort(a+1,a+4,cmp);
    sort(b+1,b+4,cmp);
    for(int i=1;i<=3;i++)
        if(a[i].x!=b[i].x||a[i].y!=b[i].y)
            return 0;
    int dx=xx[1]-x[1],dy=yy[1]-y[1];
    int d=(a[1].x-a[2].x)*(a[2].y-a[3].y)-(a[1].y-a[2].y)*(a[2].x-a[3].x);
    int m=dx*(a[2].y-a[3].y)-dy*(a[2].x-a[3].x);
    int n=(a[1].x-a[2].x)*dy-(a[1].y-a[2].y)*dx;
    return m%d==0&&n%d==0;
}
void sol(){
	for(int i=1;i<=3;i++)
        read(x[i],y[i]);
    for(int i=1;i<=3;i++)
        read(xx[i],yy[i]);
    if(chk())
    	Yes;
    else
    	No;
}
int T;
signed main(){
    read(T);
    while(T--)
    	sol();
    return 0;
}