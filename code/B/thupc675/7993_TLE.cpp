#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
struct node{int to,fl;};
struct aact{int u,p;};
struct str{int st,len;};
node nodes[15000005];ull eb[(15000005>>6)+5];
int tr[150005*26+100],bh[15000005/2+5],lvl[15000005],stk[300015];
aact act[150005];str s[150005];string raw;
int n,sig,end0,lv,tsz,rh;
inline bool cmp(const str &a,const str &b){
    return a.len!=b.len?a.len<b.len:memcmp(&raw[a.st],&raw[b.st],a.len)<0;
}
inline bool eq(const str &a,const str &b){
    return a.len==b.len&&memcmp(&raw[a.st],&raw[b.st],a.len)==0;
}
inline int trans(int f,int c){
    for(int *slot=nullptr;;f=nodes[f].fl){
        int t=nodes[f].to;
        if(t<0){
            int &x=tr[-t+c];
            if(x){
                int r=x<0?-x:x;
                if(slot) *slot=-r;
                return r;
            }
            if(!slot) slot=&x;
        }
        else if(t>0&&(t&31)==c){
            int r=t>>5;
            if(slot) *slot=-r;
            return r;}
    }
}
inline bool reach(int x,int d){
    ull m=1ULL<<(x&63);if(!(eb[x>>6]&m)) return 0;
    eb[x>>6]^=m;if(++rh==n) return 1;
    for(int b=d;x>1&&nodes[x].fl>0;){
        if(x<=lvl[b-1]) b=(x>lvl[b-2])?b-1:int(lower_bound(lvl,lvl+b-1,x)-lvl);
        int nx=nodes[x].fl;nodes[x].fl=-bh[b];bh[b]=x;x=nx;
    }
    return 0;
}
int solve(int lt){
    if(!lt) return 0;
    if(lv){
        memset(nodes,0,(lv+1)*sizeof(node));
        memset(eb,0,((lv>>6)+1)*sizeof(ull));
        memset(tr,0,tsz*sizeof(int));
        memset(bh,0,(lt+1)*sizeof(int));
    }
    tsz=2*sig;nodes[1].to=-sig;int V=1,st=0,sz=n,lcnt=0;rh=0;lvl[lcnt++]=1;
    for(int i=0;i<n;i++) act[i]={1,s[i].st};
    while(sz){
        int w=0;
        for(int k=0;k<sz;k++){
            if(k+16<sz) __builtin_prefetch(&raw[act[k+16].p]),__builtin_prefetch(&nodes[act[k+16].u]);
            int u=act[k].u,pos=act[k].p,c=(unsigned char)raw[pos];
            if(c==26){
                eb[u>>6]|=1ULL<<(u&63);
                if(pos==end0) st=u;continue;
            }
            int &t=nodes[u].to,v;
            if(!t) t=((v=++V)<<5)|c;
            else{
                if(t>0&&(t&31)!=c){
                    int o=tsz;tsz+=sig;
                    tr[o+(t&31)]=t>>5;
                    t=-o;
                }
                v=t>0?t>>5:(tr[-t+c]?tr[-t+c]:tr[-t+c]=++V);
            }
            act[w++]={v,pos+1};
        }
        sz=w;if(w) lvl[lcnt++]=V;
    }
    lv=V;
    for(int c=0;c<sig;c++) if(tr[sig+c]) nodes[tr[sig+c]].fl=1;else tr[sig+c]=-1;
    for(int u=2;u<=V;u++){
        if(u+16<=V) __builtin_prefetch(&nodes[nodes[u+16].fl]);
        int t=nodes[u].to,fu=nodes[u].fl;
        if(t>0) nodes[t>>5].fl=trans(fu,t&31);
        else for(int c=0;t<0&&c<sig;c++) if(tr[-t+c]>0) nodes[tr[-t+c]].fl=trans(fu,c);
    }
    for(int u=V;u>=2;u--) if(nodes[u].to>0){int v=nodes[u].to>>5;nodes[u].to=((eb[v>>6]>>(v&63)&1)||nodes[v].to<0)?v:nodes[v].to;}
    reach(st,lt);
    for(int d=lt;d>=1;d--)
        while(bh[d]){
            int r=bh[d];bh[d]=-nodes[r].fl;
            int top=0;stk[top++]=r;
            while(top) for(int u=stk[--top];u;){
                if(reach(u,d)) return d;
                int t=nodes[u].to;nodes[u].to=0;
                if(t>0) u=t;
                else{if(t<0) for(int c=0;c<sig;c++) if(tr[-t+c]>0) stk[top++]=tr[-t+c];u=0;}
            }
        }
    return 0;
}
int main(){
    raw.reserve(16000000);
    char tmp[1<<16],*p,*q;
    for(size_t k;(k=fread(tmp,1,sizeof(tmp),stdin));raw.append(tmp,k));
    raw.push_back('\0');p=&raw[0];while(*p&&*p<=' ') p++;
    if(!*p) return 0;
    int cmap[26];memset(cmap,-1,sizeof(cmap));
    while(*p>' ') n=n*10+(*p++-'0');
    for(int i=0;i<n;i++){
        while(*p<=' ') p++;
        for(q=p;*p>='a';p++){
            int &m=cmap[*p-'a'];
            *p=(char)(m<0?m=sig++:m);
        }
        s[i]={(int)(q-&raw[0]),(int)(p-q)};
        *p++=26;
    }
    sort(s,s+n,cmp);
    n=int(unique(s,s+n,eq)-s);
    int ml=s[0].len;end0=s[0].st+ml;
    if(n==1||sig==1){
        cout<<ml<<'\n';
        return 0;
    }
    int ans=solve(ml);
    if(ans){
        for(int i=0;i<n;i++) reverse(&raw[0]+s[i].st,&raw[0]+s[i].st+s[i].len);ans=solve(ans);
    }
    cout<<ans<<'\n';
    return 0;
}