#include<bits/stdc++.h>
#define int __int128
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
const int N=2e5+10;
int n,a[N];
int tt=0;
void gs(){
    ++tt;
    // cout<<"tst:"<<tt<<endl;
    n=read();
    int s=0;
    f(i,1,n)a[i]=read(),s+=a[i];
    static int w[100][100];
    static vector<int> I[100][100];
    memset(w,0,sizeof w);
    f(i,0,70)f(j,0,70)I[i][j].clear();
    f(i,1,n){
        if(s%a[i]){printf("No\n");/**/;return;}
        int t=s/a[i];
        int c2=0,c3=0;
        while(t%2==0)c2++,t/=2;
        while(t%3==0)c3++,t/=3;
        if(t>1){printf("No\n");/**/;return;}
        w[c2][c3]++,I[c2][c3].pb(i);
    }
    static int ct[100],lf[100][100],df[100][100];
    memset(ct,0,sizeof ct);
    memset(lf,0,sizeof lf);
    memset(df,0,sizeof df);
    ct[0]=1;
    f(i,0,70){
        F(j,70,0){
            while(w[i][j]>ct[j]){
                int s=-1;
                F(k,j-1,0)if(ct[k]){s=k;break;}
                if(!~s){printf("No\n");/**/;return;}
                f(o,s,j-1)ct[o]--,ct[o+1]+=3,df[i][o+1]++;
            }
            ct[j]-=w[i][j];
        }
        f(j,0,70)lf[i+1][j]+=ct[j],ct[j]*=2;
        f(j,0,70)if(ct[j]>n){printf("No\n");/**/;return;}
    }
    printf("Yes\n");
    f(i,0,70)assert(!ct[i]);
    int tt=0;
    f(i,0,70)f(j,0,70)tt+=lf[i][j]+df[i][j];
    printf("%lld\n",(ll)tt);
    F(i,70,0){
        F(j,70,0){
            auto gb=[&](){int s=I[i][j].back();I[i][j].pop_back();return s;};
            while(lf[i][j]){
                int a=gb(),b=gb();
                if(a>b)swap(a,b);
                if(::a[a]!=::a[b]||!::a[a]){cout<<"ERR1\n";assert(0);}
                ::a[b]=0,::a[a]*=2;
                printf("2 %lld %lld\n",(ll)a,(ll)b);
                I[i-1][j].pb(a);
                lf[i][j]--;
            }
            while(df[i][j]){
                int a=gb(),b=gb(),c=gb();
                if(a>b)swap(a,b);
                if(a>c)swap(a,c);
                if(b>c)swap(b,c);
                if(::a[a]!=::a[b]||::a[a]!=::a[c]||!::a[a]){cout<<"ERR2\n";assert(0);}
                ::a[b]=::a[c]=0,::a[a]*=3;
                printf("3 %lld %lld %lld\n",(ll)a,(ll)b,(ll)c);
                I[i][j-1].pb(a);
                df[i][j]--;
            }
        }
    }
    int cc=0;
    f(i,1,n)cc+=!a[i];
    if(cc!=n-1||a[1]!=s){printf("ERR3\n");assert(0);}
}
#define XQZ
signed main(){
#ifndef XQZ
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
#ifdef NXD
    int t=read();while(t--)
#endif
        gs();
    return 0;
}
/*
1
7
1 1 1 1 1 1 2


1
10
1 1 1 3 1 1 2 4 4 6

1
10
3 3 3 9 4 4 4 12 12 18

1
81
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 

*/