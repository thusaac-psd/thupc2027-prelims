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
const int mod=998244353;
using ll=long long;
mt19937 rng(time(0)^325799);
int n,bas,cnt=1,pw[maxn],dist[maxn];
char ls[maxn];
string str[maxn];
int st[maxn],nx[maxn],fail[maxn],hsh[maxn],dep[maxn],gt[maxn],fa[maxn];
int st_[maxn],nx_[maxn*2],st__[maxn],nx__[maxn];
pair<int,int> pool[maxn];
void check(int x,int y){
    if(dist[x]==-1){
        //printf("%d %d\n",x,y);
        if(x<=cnt)dist[x]=min(y,dep[x]);
        else dist[x]=min(y,dep[x-cnt]);
        nx_[x]=st_[dist[x]];
        st_[dist[x]]=x;
    }
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n;bas=rng()%mod;vector<int> vc;
    pw[0]=1;
    for(int i=1;i<maxn;++i)pw[i]=(ll)pw[i-1]*bas%mod;
    for(int i=1;i<=n;++i){
        cin>>str[i];
        int nw=1;
        for(int j=0;j<str[i].length();++j){
            int x=st[nw];
            //printf("%d %d %d\n",i,j,x);
            while(x){
                if(ls[x]==str[i][j]){
                    nw=x;
                    x=-1;
                    break;
                }
                x=nx[x];
            }
            if(x!=-1){
                ls[++cnt]=str[i][j];
                hsh[cnt]=((ll)hsh[nw]*bas+ls[cnt])%mod;
                pool[cnt-1]=make_pair(hsh[cnt],cnt);
                dep[cnt]=dep[nw]+1;
                fa[cnt]=nw;
                fail[cnt]=-1;
                nx[cnt]=st[nw];
                st[nw]=cnt;
                nw=cnt;
            }
        }
        vc.push_back(nw);
        gt[nw]=i;
    }
    sort(pool+1,pool+cnt);
    for(int i=1;i<=n;++i){
        int nw=vc[i-1],ng=0,hs=hsh[nw];
        while(fail[nw]==-1){
            //printf("%d %d %d\n",i,ng,nw);
            while(ng+1<str[i].length()){
                hs=(hs+(ll)(mod-pw[str[i].length()-ng-1])*str[i][ng])%mod;
                ng++;
                auto it=lower_bound(pool+1,pool+cnt,make_pair(hs,0));
                if(it->first==hs){
                    fail[nw]=it->second;
                    nx__[nw]=st__[it->second];
                    st__[it->second]=nw;
                    nw=it->second;
                    break;
                }
            }
            if(ng+1==str[i].length()){
                fail[nw]=0;
                break;
            }
        }
    }
    int S=vc[0];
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
    for(int i=0;i<vc.size();++i)ans=min(ans,dist[vc[i]]);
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
    for(int i=0;i<vc.size();++i)ans=min(ans,dist[vc[i]])/*,printf("%d %d\n",i,dist[vc[i]])*/;
    cout<<ans;
    return 0;
}