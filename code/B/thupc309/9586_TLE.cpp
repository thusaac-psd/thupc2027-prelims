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
using i128=__int128;
const ll mod=1926081719260817011;
const int CL=10000007;
mt19937_64 rng(time(0)^325799);
int n,cnt=1,ed[maxn],vt[maxn];
ll bas,*hsh,*pw;
char ls[maxn],str[maxn];
int st[maxn],nx[maxn],fail[maxn],dep[maxn],gt[maxn],fa[maxn];
int st_[maxn],nx_[maxn*2],st__[maxn],nx__[maxn];
int *dist;
int sth[CL+5],nxh[maxn];
void check(int x,int y){
    if(dist[x]==-1){
        //printf("%d %d\n",x,y);
        if(x<=cnt)dist[x]=min(y,dep[x]);
        else dist[x]=min(y,dep[x-cnt]);
        nx_[x]=st_[dist[x]];
        st_[dist[x]]=x;
    }
}
void insert(ll x,int y){
    int dy=x%CL;
    nxh[y]=sth[dy];
    sth[dy]=y;
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n;
    //n=1;
    bas=rng()%mod;
    pw=new ll[maxn];
    hsh=new ll[maxn];
    pw[0]=1;
    for(int i=1;i<maxn;++i)pw[i]=(i128)pw[i-1]*bas%mod;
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
                hsh[cnt]=((i128)hsh[nw]*bas+ls[cnt])%mod;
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
        gt[nw]=i;
    }
    for(int i=1;i<=n;++i){
        int nw=vt[i],ng=0;
        ll hs=hsh[nw];
        while(fail[nw]==-1){
            //printf("%d %d %d\n",i,ng,nw);
            while(ng+1<ed[i]-ed[i-1]){
                hs=(hs+(i128)(mod-pw[ed[i]-ed[i-1]-ng-1])*str[ed[i-1]+ng+1])%mod;
                ng++;
                int dy=hs%CL;
                for(int j=sth[dy];j;j=nxh[j])if(hsh[j]==hs){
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
    //return 0;
    delete hsh;
    delete pw;
    dist=new int[cnt*2+5];
    int S=vt[1];
    st_[dep[S]]=S;
    for(int i=1;i<=cnt*2;++i)dist[i]=-1;dist[S]=dep[S];
    int ans=maxn;
    for(int i=dep[S];i>=0;--i){
        while(st_[i]){
            int x=st_[i];st_[i]=nx_[x];
            //printf("%d %d\n",i,x);
            if(x<=cnt){
                if(gt[x])check(x+cnt,i);
                for(int j=st[x];j;j=nx[j])check(j,i);
            }
            else{
                check(x-cnt,i);
                if(fail[x-cnt]+cnt)check(fail[x-cnt]+cnt,i);
            }
        }
    }
    for(int i=1;i<=n;++i)ans=min(ans,dist[vt[i]]);
    st_[dep[S]]=S;
    for(int i=1;i<=cnt*2;++i)dist[i]=-1;dist[S]=dep[S];
    for(int i=dep[S];i>=0;--i){
        while(st_[i]){
            int x=st_[i];st_[i]=nx_[x];
            //printf("%d %d\n",i,x);
            if(x<=cnt){
                check(x+cnt,i);
                check(fa[x],i);
            }
            else{
                if(gt[x-cnt])check(x-cnt,i);
                //printf("%d\n",st__[x-cnt]);
                for(int j=st__[x-cnt];j;j=nx__[j])check(j+cnt,i);
            }
        }
    }
    for(int i=1;i<=n;++i)ans=min(ans,dist[vt[i]]);
    cout<<ans;
    return 0;
}