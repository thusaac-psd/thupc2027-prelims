#include<bits/stdc++.h>
#pragma GCC optimize(2,3,"Ofast")
#define ll int
#define N 300005
#define inf 0x3f3f3f3f
#define mod1 998244353
#define mod2 1004535809
#define M 31000005
using namespace std;
inline char nc(){
	static char buf[1000000],*p=buf,*q=buf;
	return p==q&&(q=(p=buf)+fread(buf,1,1000000,stdin),p==q)?EOF:*p++;
}
inline ll read(){
	ll res = 0,w = 1;
	char c = nc();
	while(c<'0'||c>'9')w=(c=='-'?-1:w),c=nc();
	while(c<='9'&&c>='0')res=res*10+c-'0',c=nc();
	return res*w;
}
char obuf[1<<21],*p3=obuf; 
inline void pc(char c){ 
	p3-obuf<=(1<<20)?(*p3++=c):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=c); 
} 
inline void write(ll x){ 
	if(x<0) pc('-'),x=-x; 
	if(x>9) write(x/10); 
	pc(x%10+'0'); 
}
bool p1;
ll idtot;
mt19937 rnd(time(0));
const ll s1 = rnd()%1000000000+1;
const ll s2 = rnd()%1000000000+1;
const ll c1 = rnd()%1000000000+1;
const ll c2 = rnd()%1000000000+1;
struct hsh_table{
    inline ll get(const pair<ll,ll> &x){
        return (1ll*(x.first^c1)*s1+1ll*(x.second^c2)*s2)&((1ll<<21)-1);
    }
    ll tot,la[2200005];
    pair<ll,ll> val[N];
    ll val2[N],ne[N];
    inline ll ins(const pair<ll,ll> &x,ll type){
        ll p = get(x);
        for(ll i=la[p];i;i=ne[i]) if(val[i]==x) return val2[i];
        if(type==0) return -1;
        ll y = ++idtot;
        tot++,ne[tot]=la[p],la[p]=tot,val[tot]=x,val2[tot]=y;
        return y;
    }
    inline void clear(){
        for(ll i=1;i<=tot;i++) la[get(val[i])]=0;
        tot=0;
    }
}hsh;
pair<ll,ll> pre[N],suf[N];
ll n,i,j,las_len,pt,len[N],ans=inf,id[N],b1=1,b2=1,la[M],ne[M],to[M],et,now_cnt,nid[N];
bool vis[M];
ll to1[M],to2[M],que[M],head,tail,ett,bg[M>>1];
char bin[M/2],*s[N],*pos(bin);
bool p2;
inline void merge(ll x,ll y){
    et++,ne[et]=la[x],la[x]=et,to[et]=y;
}
inline void merge2(ll x,ll y){
    ett++,to1[ett]=x,to2[ett]=y;
}
inline bool cmp(ll a,ll b){return len[a]<len[b];}
inline void bfs(ll x){
    que[head=tail=1]=x,vis[x]=1;
    while(head<=tail){
        ll tmp=que[head++];
        if(tmp<=n) now_cnt--;
        for(ll i=la[tmp];i;i=ne[i]) if(!vis[to[i]]) vis[to[i]]=1,que[++tail]=to[i];
    }
}
int main(){
    cerr<<(&p1-&p2)/1024/1024<<endl;

	n=read();
    for(i=1;i<=n;i++){
        char c=nc();
        while(c<'a'||c>'z') c=nc();
        s[i]=pos,len[i]=0;
        while(1){
            s[i][len[i]]=c,len[i]++;
            c=nc();
            if(c<'a'||c>'z') break;
        }
        pos+=len[i],ans=min(ans,len[i]);
    }

    for(i=1;i<=n;i++) id[i]=i;
    sort(id+1,id+n+1,cmp),idtot=n;
    for(i=1;i<=n;i++){
        while(las_len<len[id[i]]){
            las_len++,bg[las_len]=ett+1;
            for(j=i;j<=n;j++){
                pre[j].first=(1ll*pre[j].first*1333331+s[id[j]][las_len-1])%mod1;
                pre[j].second=(1ll*pre[j].second*1333331+s[id[j]][las_len-1])%mod2;
                suf[j].first=(1ll*suf[j].first+1ll*s[id[j]][len[id[j]]-las_len]*b1)%mod1;
                suf[j].second=(1ll*suf[j].second+1ll*s[id[j]][len[id[j]]-las_len]*b2)%mod2;
            }
            b1=1ll*b1*1333331%mod1,b2=1ll*b2*1333331%mod2;
            for(j=i;j<=n;j++) nid[j]=hsh.ins(suf[j],1);
            for(j=i;j<=n;j++){
                ll temp = hsh.ins(pre[j],0);
                if(temp!=-1) merge2(temp,j),vis[temp]=1;
            }
            for(j=i;j<=n;j++) if(vis[nid[j]]) merge2(j,nid[j]);
            hsh.clear();
        }
    }

    cerr<<"time is "<<clock()<<endl;

    for(i=1;i<=idtot;i++) vis[i]=0;
    bg[las_len+1]=ett+1,now_cnt=n,vis[1]=1,now_cnt--;
    for(i=las_len;i>=1;i--){
        for(j=bg[i];j<bg[i+1];j++){
            if(vis[to1[j]]&&!vis[to2[j]]) bfs(to2[j]);
            else if(!vis[to1[j]]&&!vis[to2[j]]) merge(to1[j],to2[j]);
        }
        if(now_cnt==0) break;
    }
    ans=min(ans,i);

    et=0;
    for(i=1;i<=idtot;i++) la[i]=0,vis[i]=0;
    bg[las_len+1]=ett+1,now_cnt=n,vis[1]=1,now_cnt--;
    for(i=las_len;i>=1;i--){
        for(j=bg[i];j<bg[i+1];j++){
            if(vis[to2[j]]&&!vis[to1[j]]) bfs(to1[j]);
            else if(!vis[to2[j]]&&!vis[to1[j]]) merge(to2[j],to1[j]);
        }
        if(now_cnt==0) break;
    }
    ans=min(ans,i);

    write(ans),pc('\n');
    cerr<<"time is "<<clock()<<endl;
	return fwrite(obuf,p3-obuf,1,stdout),0;
}