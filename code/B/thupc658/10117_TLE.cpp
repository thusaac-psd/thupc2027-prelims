#include<bits/stdc++.h>
using namespace std;
using ll=long long;
#define all(x) (x).begin(),(x).end()
const int mod1=1e9+7,mod2=1e9+9;
const int base1=2333,base2=233333;
struct hash_t{
    int val1,val2,pw1,pw2;
    hash_t():val1(0),val2(0),pw1(1),pw2(1){}
    void push_back(int c){
        val1=((ll)val1*base1+c)%mod1;
        val2=((ll)val2*base2+c)%mod2;
        pw1=(ll)pw1*base1%mod1;
        pw2=(ll)pw2*base2%mod2;
    }
    void push_front(int c){
        val1=(val1+(ll)c*pw1)%mod1;
        val2=(val2+(ll)c*pw2)%mod2;
        pw1=(ll)pw1*base1%mod1;
        pw2=(ll)pw2*base2%mod2;
    }
    void push(int c,int op){
        if(op)push_front(c);
        else push_back(c);
    }
};
const int N=1.5e5+10,V=26,M=1.5e7+10;
int n;
string s[N];
int p[N];
int cnt,cnt2;
struct node{
    ll val;
    int len,u;
    bool operator < (const node &a)const{
        return val<a.val;
    }
    bool operator == (const node &a)const{
        return make_tuple(val,len)==
               make_tuple(a.val,a.len);
    }
}buf[M],buf2[M];
vector<pair<int,int>> to[N*5],tr[N*5];
int lim=INT_MAX,ans=INT_MAX,f[N*5],vis[N*5];
void add(int u,int v,int w){
    // cerr<<u<<' '<<v<<' '<<w<<endl;
    to[u].emplace_back(v,w);
    tr[v].emplace_back(u,w);
}
int Ak;
struct Trie{
    int op;
    int rt,k,fa[N*2],pos[N*2];
    void build(int l,int r,int len,hash_t cur,int father){
        int u=++k;
        fa[u]=father;
        for(;[&](){
            for(int i=l;i<=r;i++){
                if(len==s[p[i]].length()||s[p[i]][len]!=s[p[l]][len]){
                    return 0;
                }
            }
            return 1;
        }();){
            cur.push(s[p[l]][len++],op);
            ll w=(ll)cur.val1*mod2+cur.val2;
            if(!op){
                buf[cnt++]={w,len,u};
            }else{
                buf2[cnt2++]={w,len,u};
                // int k=lower_bound(buf+1,buf+1+cnt,(node){w,0,0})-buf;
                // if(k<=cnt&&buf[k].val==w){
                //     add(n+Ak+u,n+buf[k].u,len);
                // }
            }
        }
        // cerr<<"node "<<op<<' '<<s[p[l]].substr(0,len)<<' '<<r-l+1<<endl;
        static int cnt[V+1],ne[N],w[N];
        memset(cnt,0,sizeof cnt);
        cnt[0]=l-1;
        for(int i=l;i<=r;i++){
            w[p[i]]=s[p[i]].length()==len?0:(s[p[i]][len]-'a'+1);
            // cerr<<w[p[i]]<<' ';
            cnt[w[p[i]]]++;
        }
        // cerr<<"w ";for(int i=l;i<=r;i++)cerr<<w[p[i]]<<' ';cerr<<endl;
        for(int i=1;i<=V;i++)cnt[i]+=cnt[i-1];
        for(int i=r;i>=l;i--){
            ne[cnt[w[p[i]]]--]=p[i];
        }
        for(int i=l;i<=r;i++)p[i]=ne[i];
        for(int st=l,ed;st<=r;st=ed+1){
            for(ed=st;ed<r&&w[p[ed+1]]==w[p[st]];ed++);
            // cerr<<"seg "<<st<<' '<<ed<<endl;
            if(!w[p[st]]){
                for(int i=st;i<=ed;i++)pos[p[i]]=u;
            }else{
                build(st,ed,len,cur,u);
            }
        }
    }
    void init(){
        iota(p+1,p+1+n,1);
        build(1,n,0,hash_t(),0);
    }
}A,B;
void bfs(vector<pair<int,int>> *to){
    memset(vis,0,sizeof vis);
    memset(f,0,sizeof f);
    f[1]=lim;
    vector<vector<int>> q(lim+1);
    q[lim].push_back(1);
    while(1){
        for(int i=lim;i>=1;i--){
            for(;!q[i].empty();){
                int u=q[i].back();
                q[i].pop_back();
                if(vis[u])continue;
                vis[u]=1;
                // cerr<<"vis "<<u<<' '<<f[u]<<endl;
                for(auto [v,w]:to[u]){
                    if(f[v]<min(w,f[u])){
                        // cerr<<"visit "<<u<<' '<<v<<' '<<w<<endl;
                        f[v]=min(w,f[u]);
                        q[f[v]].push_back(v);
                    }
                }
                goto ed;
            }
        }
        break;
        ed:;
    }
    for(int i=1;i<=n;i++)ans=min(ans,f[i]);
}
mt19937 rnd(0);
int rand(int l,int r){
    return uniform_int_distribution<int>(l,r)(rnd);
}
void Sort(node *a,int n){
    static node ne[M];
    ll base=1;
    for(int t=0;t<60;t+=12){
        static int tot[1<<12];
        static const int U=(1<<12)-1;
        memset(tot,0,sizeof tot);
        for(int i=0;i<n;i++)tot[a[i].val>>t&U]++;
        for(int i=1;i<=U;i++)tot[i]+=tot[i-1];
        for(int i=n-1;i>=0;i--)ne[--tot[a[i].val>>t&U]]=a[i];
        for(int i=0;i<n;i++)a[i]=ne[i];
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    // n=1.5e5;
    // for(int i=1;i<=n;i++){
    //     for(int j=1;j<=100;j++){
    //         s[i].push_back('a'+rand(0,25));
    //     }
    //     lim=min<int>(lim,s[i].length());
    // }
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        lim=min<int>(lim,s[i].length());
    }
    A.op=0;
    A.init();
    for(int i=1;i<=n;i++){
        reverse(all(s[i]));
    }
    // Ak=A.k;
    B.op=1;
    B.init();
    // sort(buf,buf+cnt,[&](auto x,auto y){
    //     return x.val<y.val;
    // });
    // sort(buf2,buf2+cnt2,[&](auto x,auto y){
    //     return x.val<y.val;
    // });
    Sort(buf,cnt);
    Sort(buf2,cnt2);
    for(int i=0,j=0;i<cnt&&j<cnt2;){
        if(buf[i].val!=buf2[j].val){
            (buf[i].val<buf2[j].val?i:j)++;
        }else{
            add(n+A.k+buf2[j].u,n+buf[i].u,buf[i].len);
            i++,j++;
        }
    }
    // for(int l=1,r;l<=cnt;l=r){
    //     for(r=l+1;r<=cnt&&buf[q[l]].len==buf[q[r]].len;r++);
    //     sort(q+l,q+r,[&](int x,int y){
    //         return buf[x].val<buf[y].val;
    //     });
    //     for(int i=l+1;i<r;i++){
    //         int x=q[i-1],y=q[i];
    //         if(buf[x]==buf[y]){
    //             assert((buf[x].u>0)!=(buf[y].u>0));
    //             if(buf[y].u<0){
    //                 // cerr<<buf[y].u<<' '<<buf[x].u<<' '<<buf[y].len<<endl;
    //                 add(n+A.k-buf[y].u,n+buf[x].u,buf[y].len);
    //             }else{
    //                 // cerr<<buf[x].u<<' '<<buf[y].u<<' '<<buf[y].len<<endl;
    //                 add(n+A.k-buf[x].u,n+buf[y].u,buf[y].len);
    //             }
    //         }
    //     }
    // }
    // cerr<<cnt<<endl;
    // for(int i=1;i<cnt;i++){
    //     if(buf[i-1]==buf[i]){
    //         assert((buf[i-1].u>0)!=(buf[i].u>0));
    //         if(buf[i].u<0){
    //             // cerr<<buf[i].u<<' '<<buf[i-1].u<<' '<<buf[i].len<<endl;
    //             add(n+A.k-buf[i].u,n+buf[i-1].u,buf[i].len);
    //         }else{
    //             // cerr<<buf[i-1].u<<' '<<buf[i].u<<' '<<buf[i].len<<endl;
    //             add(n+A.k-buf[i-1].u,n+buf[i].u,buf[i].len);
    //         }
    //     }
    // }
    for(int i=1;i<=A.k;i++)if(A.fa[i]){
        add(n+A.fa[i],n+i,lim);
    }
    for(int i=1;i<=B.k;i++)if(B.fa[i]){
        add(n+A.k+i,n+A.k+B.fa[i],lim);
    }
    for(int i=1;i<=n;i++){
        add(i,n+A.k+B.pos[i],lim);
        add(n+A.pos[i],i,lim);
    }
    bfs(to);
    bfs(tr);
    cout<<ans<<'\n';
    return 0;
}