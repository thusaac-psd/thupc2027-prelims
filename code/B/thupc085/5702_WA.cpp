#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
const ull base=911382323ULL;
const int maxn=300001;
const int maxs=15000005;
int n,stp[maxn],lens[maxn];
char as[maxs];
ull pref[maxs+1],hkey[maxn*2];
int minl;
int prei[maxn],sufi[maxn],headf[maxn*2],headr[maxn*2];
int tor[maxn*2],tof[maxn*2],nxtr[maxn*2],nxtf[maxn*2],stk[maxn*2],hval[maxn*2];
char vis[maxn*2];
int hsz;
ull pow_mod(ull a,int b){
    ull res=1;
    while(b>0){
        if(b&1) res*=a;
        a*=a;
        b>>=1;
    }
    return res;
}
int hfind(ull h){
    int idx=(int)(h%hsz);
    while(hval[idx]!=-1){
        if(hkey[idx]==h) return hval[idx];
        idx=(idx+1)%hsz;
    }
    return -1;
}
void hinsert(ull h,int v){
    int idx=(int)(h%hsz);
    while(hval[idx]!=-1){
        if(hkey[idx]==h){
            hval[idx]=v;
            return ;
        }
        idx=(idx+1)%hsz;
    }
    hkey[idx]=h;
    hval[idx]=v;
}
bool check(int x){
    ull powx=pow_mod(base,x);
    hsz=n*4+17;
    for(int i=0;i<hsz;i++) hval[i]=-1;
    int m=0;
    for(int i=0;i<n;i++){
        int p=stp[i];
        ull h=pref[p+x]-pref[p]*powx;
        int id=hfind(h);
        if(id==-1){
            hinsert(h,m);
            prei[i]=m++;
        }else{
            prei[i]=id;
        }
    }
    for(int i=0;i<n;i++){
        int p=stp[i];
        int l=lens[i];
        ull h=pref[p+l]-pref[p+l-x]*powx;
        int id=hfind(h);
        if(id==-1) return 0;
        sufi[i]=id;
    }
    int N=n+m;
    for(int i=0;i<N;i++){
        headf[i]=-1;
        headr[i]=-1;
    }
    int ecf=0,ecr=0;
    for(int i=0;i<n;i++){
        int t=n+sufi[i];
        tof[ecf]=t;
        nxtf[ecf]=headf[i];
        headf[i]=ecf++;
        tor[ecr]=i;
        nxtr[ecr]=headr[t];
        headr[t]=ecr++;
        t=n+prei[i];
        tof[ecf]=i;
        nxtf[ecf]=headf[t];
        headf[t]=ecf++;
        tor[ecr]=t;
        nxtr[ecr]=headr[i];
        headr[i]=ecr++;
    }
    for(int i=0;i<N;i++){
        vis[i]=0;
    }
    int tp=0;
    stk[tp++]=0;
    vis[0]=1;
    while(tp>0){
        int u=stk[--tp];
        for(int e=headf[u];e!=-1;e=nxtf[e]){
            int v=tof[e];
            if(!vis[v]){
                vis[v]=1;
                stk[tp++]=v;
            }
        }
    }
    for(int i=0;i<n;i++){
        if(!vis[i]) return 0;
    }
    for(int i=0;i<N;i++){
        vis[i]=0;
    }
    tp=0;
    stk[tp++]=0;
    vis[0]=1;
    while(tp>0){
        int u=stk[--tp];
        for(int e=headr[u];e!=-1;e=nxtr[e]){
            int v=tor[e];
            if(!vis[v]){
                vis[v]=1;
                stk[tp++]=v;
            }
        }
    }
    for(int i=0;i<n;i++){
        if(!vis[i]) return 0;
    }
    return 1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n;
    int tot=0;
    minl=INT_MAX;
    for(int i=0;i<n;i++){
        string s;
        cin>>s;
        stp[i]=tot;
        lens[i]=(int)s.size();
        if(lens[i]<minl) minl=lens[i];
        for(int j=0;j<(int) s.size();j++){
            as[tot++]=s[j];
        }
    }
    pref[0]=0;
    for(int i=0;i<tot;i++){
        pref[i+1]=pref[i]*base+(ull)(as[i]-'a'+1);
    }
    int l=0,r=minl,ans=0;
    while(l<=r){
        int mid=(l+r)>>1;
        if(check(mid)){
            ans=mid;
            l=mid+1;
        }else{
            r=mid-1;
        }
    }
    cout<<ans<<endl;
    return 0;
}