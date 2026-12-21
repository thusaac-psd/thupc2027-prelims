#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll M=1000000007;
const int N=300005;
int n;
ll k,a[N];
int hd[N],nx[N*2],to[N*2],ec;
int par[N],dep[N],ah[N],da[N],ord[N],on,pa[N],sv[N*2],ss[N*2],sp,cn[N],ch[N],cxn[N],cid[N],cc;
ll f[N],fi[N],bf[N],bfi[N],ml[N],iv[N];
int bc[N],db[N],dn,tc[N],dirs[N],dnn,dist[N],fst[N],q[N],qh,qt;
ll mod_pow(ll a,ll e){
    ll r=1;
    while(e){
        if(e&1)r=r*a%M;
        a=a*a%M;
        e>>=1;
    }
    return r;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        cin>>n>>k;
        ec=0;
        memset(hd,-1,sizeof(int)*(n+1));
        for(int i=0;i<n-1;++i){
            int u,v;
            cin>>u>>v;
            --u;
            --v;
            to[ec]=v;
            nx[ec]=hd[u];
            hd[u]=ec++;
            to[ec]=u;
            nx[ec]=hd[v];
            hd[v]=ec++;
        }
        for(int i=0;i<n;++i)cin>>a[i];
        for(int i=2;i<=n+2;++i){
            iv[i]=M-(M/i)*iv[M%i]%M;
        }
        ll ans=0;
        if(k>0||(k<0&&((-k)&1))){
            ans=n;
            for(int s=0;s<n;++s){
                for(int i=0;i<n;++i)dist[i]=-1;
                qh=qt=0;
                dist[s]=0;
                q[qt++]=s;
                while(qh<qt){
                    int u=q[qh++];
                    for(int e=hd[u];e!=-1;e=nx[e]){
                        int v=to[e];
                        if(dist[v]==-1){
                            dist[v]=dist[u]+1;
                            q[qt++]=v;
                        }
                    }
                }
                for(int j=s+1;j<n;++j){
                    int d=dist[j];
                    ll rhs=(ll)d+k;
                    if(rhs<0)continue;
                    ll diff=llabs(a[s]-a[j]);
                    if(diff==rhs){
                        ++ans;
                        if(ans>=M)ans-=M;
                    }
                }
            }
            cout<<ans%M<<'\n';
            continue;
        }
        if(k==0){
            ll p2[N];
            p2[0]=1;
            for(int i=1;i<=n;++i)p2[i]=p2[i-1]*2%M;
            ans=n;
            int sv2[N],ss2[N],sp2,pv[N],dv[N],cv[N];
            for(int x=0;x<n;++x){
                sp2=0;
                sv2[sp2]=x;
                ss2[sp2]=-1;
                sp2++;
                pv[x]=-1;
                dv[x]=0;
                cv[x]=1;
                while(sp2>0){
                    sp2--;
                    int v=sv2[sp2],p=ss2[sp2];
                    for(int e=hd[v];e!=-1;e=nx[e]){
                        int u=to[e];
                        if(u==p)continue;
                        int d2=dv[v]+1;
                        bool ok=(a[u]==a[x]-d2);
                        int c2=cv[v]+(ok?1:0);
                        if(ok){
                            ans=(ans+p2[c2-2])%M;
                        }
                        pv[u]=v;
                        dv[u]=d2;
                        cv[u]=c2;
                        sv2[sp2]=u;
                        ss2[sp2]=v;
                        sp2++;
                    }
                }
            }
            cout<<ans%M<<'\n';
            continue;
        }
        ll D=-k;
        int h=(int)(D/2);
        ll ane=0;
        for(int x=0;x<n;++x){
            for(int i=0;i<n;++i){
                par[i]=-1;
                dep[i]=0;
            }
            on=0;
            sp=0;
            sv[sp]=x;
            ss[sp]=0;
            sp++;
            par[x]=-1;
            dep[x]=0;
            pa[0]=x;
            while(sp>0){
                sp--;
                int v=sv[sp],st=ss[sp];
                if(st==0){
                    ord[on++]=v;
                    pa[dep[v]]=v;
                    if(dep[v]>=h){
                        ah[v]=pa[dep[v]-h];
                        da[v]=pa[dep[v]-h+1];
                    }
                    sv[sp]=v;
                    ss[sp]=1;
                    sp++;
                    for(int e=hd[v];e!=-1;e=nx[e]){
                        int u=to[e];
                        if(u==par[v])continue;
                        par[u]=v;
                        dep[u]=dep[v]+1;
                        sv[sp]=u;
                        ss[sp]=0;
                        sp++;
                    }
                }
            }
            for(int i=0;i<n;++i){
                cn[i]=0;
                ch[i]=-1;
            }
            cc=0;
            ll tg=a[x]+D;
            for(int v=0;v<n;++v){
                if(dep[v]>=D&&(ll)a[v]+dep[v]==tg){
                    if(a[v]<a[x]||(a[v]==a[x]&&v>x)){
                        int p=ah[v];
                        int d=da[v];
                        cn[d]++;
                        cid[cc]=v;
                        cxn[cc]=ch[p];
                        ch[p]=cc++;
                    }
                }
            }
            for(int i=0;i<n;++i){
                f[i]=1;
                fi[i]=1;
            }
            for(int v=0;v<n;++v){
                if(v==x)continue;
                int p=par[v];
                int fa=1+cn[v];
                f[p]=f[p]*fa%M;
                fi[p]=fi[p]*iv[fa]%M;
            }
            for(int v=0;v<n;++v){
                if(v==x)continue;
                int p=par[v];
                int fa=1+cn[v];
                bf[v]=f[p]*iv[fa]%M;
                bfi[v]=(ll)fa*fi[p]%M;
            }
            for(int i=0;i<n;++i)ml[i]=1;
            ml[x]=1;
            for(int i=0;i<on;++i){
                int v=ord[i];
                if(v==x)continue;
                int p=par[v];
                ml[v]=ml[p];
                if(dep[v]>=h)ml[v]=ml[v]*bf[da[v]]%M;
            }
            for(int i=0;i<n;++i)bc[i]=0;
            for(int p=0;p<n;++p){
                if(ch[p]==-1)continue;
                ll A=a[cid[ch[p]]];
                if(A>=a[x])continue;
                ll P=f[p];
                for(int e=ch[p];e!=-1;e=cxn[e]){
                    int y=cid[e];
                    int dy=da[y];
                    int b=bc[dy];
                    int ff=1+cn[dy]-b;
                    ll Fc=P*iv[ff]%M;
                    ll ad=ml[y]*Fc%M*bfi[dy]%M;
                    ane+=ad;
                    if(ane>=M)ane-=M;
                    ++bc[dy];
                    int nf=1+cn[dy]-bc[dy];
                    P=P*nf%M*iv[ff]%M;
                }
                for(int e=ch[p];e!=-1;e=cxn[e]){
                    bc[da[cid[e]]]=0;
                }
            }
        }
        ll aeq=0;
        if(h>0){
            for(int c=0;c<n;++c){
                for(int i=0;i<n;++i){
                    dist[i]=-1;
                    fst[i]=-1;
                }
                qh=qt=0;
                dist[c]=0;
                q[qt++]=c;
                for(int e=hd[c];e!=-1;e=nx[e]){
                    int u=to[e];
                    dist[u]=1;
                    fst[u]=u;
                    q[qt++]=u;
                }
                while(qh<qt){
                    int v=q[qh++];
                    if(dist[v]>=h)continue;
                    for(int e=hd[v];e!=-1;e=nx[e]){
                        int u=to[e];
                        if(dist[u]==-1){
                            dist[u]=dist[v]+1;
                            fst[u]=fst[v];
                            q[qt++]=u;
                        }
                    }
                }
                dn=0;
                for(int v=0;v<n;++v){
                    if(dist[v]==h){
                        db[dn++]=v;
                    }
                }
                if(dn==0)continue;
                for(int i=0;i<n;++i)tc[i]=0;
                int i=0;
                while(i<dn){
                    ll A=a[db[i]];
                    int j=i;
                    dnn=0;
                    while(j<dn&&a[db[j]]==A){
                        int d=fst[db[j]];
                        if(tc[d]==0)dirs[dnn++]=d;
                        tc[d]++;
                        ++j;
                    }
                    ll pr=1;
                    ll sm=0;
                    for(int t=0;t<dnn;++t){
                        int d=dirs[t];
                        int cnum=tc[d];
                        pr=pr*(1+cnum)%M;
                        sm+=cnum;
                        tc[d]=0;
                    }
                    ll w=(pr-1-sm)%M;
                    if(w<0)w+=M;
                    aeq+=w;
                    if(aeq>=M)aeq-=M;
                    i=j;
                }
            }
        }
        ans=(ane+aeq+n)%M;
        cout<<ans<<'\n';
    }
    return 0;
}