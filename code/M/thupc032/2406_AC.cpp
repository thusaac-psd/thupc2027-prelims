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
void gs(){
    cout<<"Mirror";   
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