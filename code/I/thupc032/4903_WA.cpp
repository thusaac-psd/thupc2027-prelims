#include<bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define f(i,j,n) for(int i=(j);i<=(n);i++)
#define F(i,n,j) for(int i=(n);i>=(j);i--)
#define rep(v,x) for(auto v:x)
#define per(v,x) for(auto it=(x).rbegin();it!=(x).rend();++it)if (auto v=*it;true)
#define updmax(a,b) a=max(a,b)
#define updmin(a,b) a=min(a,b)
#define updsum(a,b) a=(a+(b))%mod
#define updtim(a,b) a=a*(b)%mod
#define pb push_back
#define arr(x) array<int,x>
#define pri_grt(x) x,vector<x>,greater<x>
using namespace std;
typedef pair<int,int> pii;
const int inf=LLONG_MAX/2;
namespace fsd{
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,MAXSIZE,stdin),p1==p2)?EOF:*p1++)
    const int MAXSIZE=1<<20;
    char buf[MAXSIZE],*p1,*p2;
    inline int read(){
        int ak=0,ioi=1;char c=gc();
        while(!isdigit(c)){if(c=='-')ioi=-1;c=gc();}
        while(isdigit(c))ak=ak*10+(c^48),c=gc();
        return ak*ioi;
    }
    inline string reads(){
        string o="";
        char p=gc();
        while(p>'z'||p<'a'){p=gc();}
        while(p<='z'&&p>='a'){o+=p;p=gc();}
        return o;
    }
    inline char readc(){
        char p=gc();
        while(!((p<='z'&&p>='a')||(p<='Z'&&p>='A'))){p=gc();}
        return p;
    }
    inline long double readd(){
        long double ak=0;int ioi=1;char c=gc();
        while(!isdigit(c)){if(c=='-')ioi=-1;c=gc();}
        while(isdigit(c))ak*=10,ak+=c-'0',c=gc();
        if(c=='.'){
            c=gc();
            long double q=0.1;
            while(isdigit(c))ak+=(c-'0')*q,q*=0.1,c=gc();
        }
        return ak*ioi;
    }
}
using fsd::read;
#define NXD
arr(2) s[3],t[3];
arr(2) gt(arr(2) c,arr(2) d,arr(2) x,arr(2) X){
    X[0]-=x[0],X[1]-=x[1];
    int p=d[0]*c[1]-d[1]*c[0],q=X[0]*c[1]-X[1]*c[0];
    if(!p||q%p)return {inf,inf};
    int y=q/p;
    if(c[0]){
        p=c[0],q=X[0]-d[0]*y;
        if(q%p)return {inf,inf};
        return {q/p,y};
    }else if(c[1]){
        p=c[1],q=X[1]-d[1]*y;
        if(q%p)return {inf,inf};
        return {q/p,y};
    }
    return {inf,inf};
}
arr(2) operator +(arr(2) a,arr(2) b){return {a[0]+b[0],a[1]+b[1]};}
arr(2) operator -(arr(2) a,arr(2) b){return {a[0]-b[0],a[1]-b[1]};}
bool check(){
    arr(2) c={s[1][0]-s[0][0],s[1][1]-s[0][1]};
    arr(2) d={s[2][0]-s[0][0],s[2][1]-s[0][1]};
    arr(2) w[3];
    f(i,0,2)w[i]=gt(c,d,s[0],t[i]);
    f(i,0,2)if(w[i][0]==inf)return 0;else{
        if(((w[i][1]-w[i][0])%3+3)%3!=(3-i)%3)return 0;
    }
    int l,r;
    if(t[0]-d==t[1])l=0;
    else if(t[0]+c==t[1])l=1;
    else if(t[0]+d-c==t[1])l=2;
    else return 0;
    if(t[0]+d==t[2])r=0;
    else if(t[0]-c==t[2])r=1;
    else if(t[0]-d+c==t[2])r=2;
    else return 0;
    return l!=r;
}
void gs(){
    f(i,0,2)s[i][0]=read(),s[i][1]=read();
    f(i,0,2)t[i][0]=read(),t[i][1]=read();
    if(check()){printf("Yes\n");return;}
    printf("No\n");
}
#define XQZ
signed main(){
#ifndef XQZ
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
#ifdef NXD
    int t=0;cin>>t;while(t--)
#endif
        gs();
    return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

*/