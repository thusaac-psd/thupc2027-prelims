#include<bits/stdc++.h>
#define ll int
#define N 300005
#define inf 0x3f3f3f3f
#define mod1 998244353
#define mod2 1004535809
#define M 30200005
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
struct hsh_table{
    inline ll get(const pair<ll,ll> &x){
        return (1ll*x.first*131+x.second)&((1ll<<21)-1);
    }
    ll tot,la[2200005];
    pair<ll,ll> val[N];
    ll val2[N],ne[N];
    inline ll ins(const pair<ll,ll> &x){
        ll p = get(x);
        for(ll i=la[p];i;i=ne[i]) if(val[i]==x) return val2[i];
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
ll n,i,j,las_len,pt,len[N],ans=inf,id[N],b1=1,b2=1,la[M],fro[M],ne[M],to[M],val[M],et,dis[M];
ll la2[M/2],ne2[M],to2[M],et2;
char bin[M/2],*s[N],*pos(bin);
bool p2;
inline void merge(ll x,ll y,ll z){
    et++,ne[et]=la[x],la[x]=et,fro[et]=x,to[et]=y,val[et]=z;
}
inline void ins(ll x,ll y){
    et2++,ne2[et2]=la2[x],la2[x]=et2,to2[et2]=y;
}
inline ll pop(ll x){
    ll temp=to2[la2[x]];
    la2[x]=ne2[la2[x]];
    return temp;
}
inline bool cmp(ll a,ll b){return len[a]<len[b];}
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
            las_len++;
            for(j=i;j<=n;j++){
                pre[j].first=(1ll*pre[j].first*13331+s[id[j]][las_len-1])%mod1;
                pre[j].second=(1ll*pre[j].second*13331+s[id[j]][las_len-1])%mod2;
                suf[j].first=(1ll*suf[j].first+1ll*s[id[j]][len[id[j]]-las_len]*b1)%mod1;
                suf[j].second=(1ll*suf[j].second+1ll*s[id[j]][len[id[j]]-las_len]*b2)%mod2;
            }
            b1=1ll*b1*13331%mod1,b2=1ll*b2*13331%mod2;
            for(j=i;j<=n;j++){
                merge(hsh.ins(pre[j]),j,las_len);
                merge(j,hsh.ins(suf[j]),las_len);
            }
            hsh.clear();
        }
    }

    cerr<<"time is "<<clock()<<endl;

    memset(dis,0,sizeof(dis)),et2=0;
    dis[1]=len[1],pt=len[1],ins(len[1],1);
    while(pt>=0){
        if(!la2[pt]){pt--;continue;}
        ll temp=pop(pt);
        if(dis[temp]!=pt) continue;
        // cout<<temp<<" "<<pt<<endl;
        for(i=la[temp];i;i=ne[i]){
            if(dis[to[i]]<min(dis[temp],val[i])){
                dis[to[i]]=min(dis[temp],val[i]);
                ins(dis[to[i]],to[i]);
            }
        }
    }
    for(i=1;i<=n;i++) ans=min(ans,dis[i]);


    ll temp=et;
    et=0;
    for(i=1;i<=idtot;i++) la[i]=0;
    for(i=1;i<=temp;i++) merge(to[i],fro[i],val[i]);

    memset(dis,0,sizeof(dis)),et2=0;
    dis[1]=len[1],pt=len[1],ins(len[1],1);
    while(pt>=0){
        if(!la2[pt]){pt--;continue;}
        ll temp=pop(pt);
        if(dis[temp]!=pt) continue;
        // cout<<temp<<" "<<pt<<endl;
        for(i=la[temp];i;i=ne[i]){
            if(dis[to[i]]<min(dis[temp],val[i])){
                dis[to[i]]=min(dis[temp],val[i]);
                ins(dis[to[i]],to[i]);
            }
        }
    }
    for(i=1;i<=n;i++) ans=min(ans,dis[i]);

    write(ans),pc('\n');
    cerr<<"time is "<<clock()<<endl;
	return fwrite(obuf,p3-obuf,1,stdout),0;
}