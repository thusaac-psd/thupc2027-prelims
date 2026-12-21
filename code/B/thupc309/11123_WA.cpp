#pragma GCC target("avx")
#pragma GCC optimize(2)
#pragma GCC optimize(3)
#pragma GCC optimize("Ofast")
#pragma GCC optimize("inline")
#pragma GCC optimize("-fgcse")
#pragma GCC optimize("-fgcse-lm")
#pragma GCC optimize("-fipa-sra")
#pragma GCC optimize("-ftree-pre")
#pragma GCC optimize("-ftree-vrp")
#pragma GCC optimize("-fpeephole2")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-fsched-spec")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("-falign-jumps")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-falign-labels")
#pragma GCC optimize("-fdevirtualize")
#pragma GCC optimize("-fcaller-saves")
#pragma GCC optimize("-fcrossjumping")
#pragma GCC optimize("-fthread-jumps")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fwhole-program")
#pragma GCC optimize("-freorder-blocks")
#pragma GCC optimize("-fschedule-insns")
#pragma GCC optimize("inline-functions")
#pragma GCC optimize("-ftree-tail-merge")
#pragma GCC optimize("-fschedule-insns2")
#pragma GCC optimize("-fstrict-aliasing")
#pragma GCC optimize("-fstrict-overflow")
#pragma GCC optimize("-falign-functions")
#pragma GCC optimize("-fcse-skip-blocks")
#pragma GCC optimize("-fcse-follow-jumps")
#pragma GCC optimize("-fsched-interblock")
#pragma GCC optimize("-fpartial-inlining")
#pragma GCC optimize("no-stack-protector")
#pragma GCC optimize("-freorder-functions")
#pragma GCC optimize("-findirect-inlining")
#pragma GCC optimize("-fhoist-adjacent-loads")
#pragma GCC optimize("-frerun-cse-after-loop")
#pragma GCC optimize("inline-small-functions")
#pragma GCC optimize("-finline-small-functions")
#pragma GCC optimize("-ftree-switch-conversion")
#pragma GCC optimize("-foptimize-sibling-calls")
#pragma GCC optimize("-fexpensive-optimizations")
#pragma GCC optimize("-funsafe-loop-optimizations")
#pragma GCC optimize("inline-functions-called-once")
#pragma GCC optimize("-fdelete-null-pointer-checks")
#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#include<set>
#include<cstdlib>
#include<map>
#include<bitset>
#include<random>
#include<ctime>
#include<stdint.h>
#include<queue>
#include<cassert>
#include<climits>
#include<memory>
using namespace std;
const int maxn=15000005;
using ll=long long;
const int mod=998244853;
const int mod_=1000000007;
const int CL=(1<<24)-1;
mt19937_64 rng(time(0)^325799);
int n,cnt=1,ed[maxn/90],vt[maxn/90],num,cnum,ans=maxn;
int bas,hsh[maxn],pw[maxn],hsh_[maxn],pw_[maxn];
char ls[maxn],str[maxn];
int st[maxn],nx[maxn],fail[maxn],dep[maxn],gt[maxn],fa[maxn];
int st_[maxn],nx_[maxn*2],st__[maxn],nx__[maxn];
int dist[maxn*2];
int sth[CL+5],nxh[maxn];
void check(int x,int y){
    if(dist[x]==-1){
        dist[x]=y;
        nx_[x]=st_[y];
        st_[y]=x;
        if(x<=cnt&&gt[x])cnum++,ans=min(ans,y);
    }
}
void insert(int x,int y){
    int dy=x&CL;
    nxh[y]=sth[dy];
    sth[dy]=y;
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n;
    //n=1;
    bas=rng()%mod;
    //pw=new ll[maxn];
    //hsh=new ll[maxn];
    pw[0]=pw_[0]=1;
    for(int i=1;i<maxn;++i){
        pw[i]=(ll)pw[i-1]*bas%mod;
        pw_[i]=(ll)pw_[i-1]*bas%mod_;
    }
    hsh[1]=0;
    for(int i=1;i<=n;++i){
        cin>>str+ed[i-1]+1;
        //for(int i=1;i<=15000000;++i)str[i]='a';
        ed[i]=ed[i-1]+strlen(str+ed[i-1]+1);
        int nw=1;
        for(int j=ed[i-1]+1;j<=ed[i];++j){
            int x=st[nw];
            //printf("%d %d %d\n",i,j,x);
            while(x){
                if(ls[x]==str[j]){
                    nw=x;
                    x=-1;
                    break;
                }
                x=nx[x];
            }
            if(x!=-1){
                ls[++cnt]=str[j];
                hsh[cnt]=((ll)hsh[nw]*bas+ls[cnt])%mod;
                hsh_[cnt]=((ll)hsh_[nw]*bas+ls[cnt])%mod_;
                insert(hsh[cnt],cnt);
                dep[cnt]=dep[nw]+1;
                fa[cnt]=nw;
                fail[cnt]=-1;
                nx[cnt]=st[nw];
                st[nw]=cnt;
                nw=cnt;
            }
        }
        vt[i]=nw;
        if(!gt[nw])++num;
        gt[nw]=i;
    }
    for(int i=1;i<=n;++i){
        int nw=vt[i],ng=0;
        int hs=hsh[nw],hs_=hsh_[nw];
        while(fail[nw]==-1){
            //printf("%d %d %d\n",i,ng,nw);
            while(ng+1<ed[i]-ed[i-1]){
                hs=(hs+(ll)(mod-pw[ed[i]-ed[i-1]-ng-1])*str[ed[i-1]+ng+1])%mod;
                hs_=(hs_+(ll)(mod_-pw_[ed[i]-ed[i-1]-ng-1])*str[ed[i-1]+ng+1])%mod_;
                ng++;
                int dy=hs&CL;
                for(int j=sth[dy];j;j=nxh[j])if(hsh[j]==hs&&hsh_[j]==hs_){
                    fail[nw]=j;
                    nx__[nw]=st__[j];
                    st__[j]=nw;
                    nw=j;
                    dy=-1;
                    break;
                }
                if(dy==-1)break;
            }
            if(ng+1==ed[i]-ed[i-1]){
                fail[nw]=0;
                break;
            }
        }
    }
    if(ed[n]>10000000)return 0;
    //delete hsh;
    //delete pw;
    //dist=new int[cnt*2+5];
    int S=vt[1];
    for(int i=1;i<=cnt*2;++i)dist[i]=-1;
    cnum=0;
    check(S,dep[S]);
    for(int i=dep[S];cnum<num;--i){
        while(st_[i]&&cnum<num){
            int x=st_[i];st_[i]=nx_[x];
            //printf("%d %d\n",i,x);
            if(x<=cnt){
                if(gt[x])check(x+cnt,i);
                for(int j=st[x];j;j=nx[j])check(j,i);
            }
            else{
                check(x-cnt,i);
                if(fail[x-cnt])check(fail[x-cnt]+cnt,min(i,dep[fail[x-cnt]]));
            }
        }
    }
    for(int i=0;i<=dep[S];++i){
        for(int j=st_[i],t;j;){
            t=nx_[j];
            nx_[j]=0;
            j=t;
        }
        st_[i]=0;
    }
    for(int i=1;i<=cnt*2;++i)dist[i]=-1;
    cnum=0;
    check(S,dep[S]);
    for(int i=dep[S];cnum<num;--i){
        while(st_[i]&&cnum<num){
            int x=st_[i];st_[i]=nx_[x];
            //printf("%d %d\n",i,x);
            if(x<=cnt){
                check(x+cnt,i);
                check(fa[x],min(i,dep[x]-1));
            }
            else{
                if(gt[x-cnt])check(x-cnt,i);
                //printf("%d\n",st__[x-cnt]);
                for(int j=st__[x-cnt];j;j=nx__[j])check(j+cnt,i);
            }
        }
    }
    cout<<ans;
    return 0;
}