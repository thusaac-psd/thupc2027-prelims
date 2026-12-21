#include<bits/stdc++.h>
using namespace std;
char buf1[1<<21],*p1=buf1+(1<<21),*p2=buf1+(1<<21);
char _getchar(){
    if(p1==p2)fread(p1=buf1,1<<21,1,stdin);
    return *p1++;
}
int read(){
    int x=0;char c=_getchar();
    while(c<'0'||c>'9')c=_getchar();
    while(c>='0'&&c<='9')x=x*10+(c^'0'),c=_getchar();
    return x;
}
#define ll long long
#define ull unsigned long long
using ul=ull;
const ll mod1=1e9+7,mod2=1e9+9;
const ll base1=2333,base2=1145;
int n,m;
string str[150005];
int len[150005];
int id[150005],id1[150005],pos[150005];
vector<ll> H1[150005],H2[150005];
vector<ll> h1[150005],h2[150005];
bool cmp(int x,int y){return len[x]!=len[y]?len[x]>len[y]:x<y;}
bool cmp_(int x,int y){
    int l=0,r=min(len[x],len[y]);
    while(l<r){
        int mid=l+r+1>>1;
        if(H1[x][mid-1]!=H1[y][mid-1]||H2[x][mid-1]!=H2[y][mid-1])r=mid-1;
        else l=mid;
    }
    if(l==len[x])return 1;
    if(l==len[y])return 0;
    return str[x][l]<str[y][l];
}
int fa[150005];
int get(int x){return x==fa[x]?x:fa[x]=get(fa[x]);}
int tot;
vector<pair<int,int>> edge[150005];
void del(int x){
    // printf("del %d\n",x);
    fa[x]=get(x+1);
}
void dfs(int x){
    del(x);
    for(auto e:edge[x])for(int i=get(e.first);i<=e.second;i=get(i))dfs(i);
}
int cntt;
const int N=3e5+5;
struct Htbb{
    static constexpr int M=(1<<20)+100;
    int hd[M+3],to[N],ct,lw[N],up[N];
    ul ed[N];
    static int hc(ul v){
        // v^=v<<13,v^=v>>7;
        // return (v^(v<<17))%M;
        return v&1048575;
    }
    // int operator[](ul x){
    //     int &p=hd[hc(x)];
    //     for(int i=p;i;i=to[i])
    //         if(ed[i]==x)return i;
    //     ed[++ct]=x,to[ct]=p;
    //     return p=ct;
    // }
    void ins(ul x,int k){//++cntt;
        int &p=hd[hc(x)];
        for(int i=p;i;i=to[i])
            if(ed[i]==x){
                lw[i]=min(lw[i],k);
                up[i]=max(up[i],k);
                return;
            }
        ed[++ct]=x;
        to[ct]=p,p=ct;
        lw[p]=up[p]=k;
    }
    int fd(ul x){
        int &p=hd[hc(x)];
        for(int i=p;i;i=to[i])
            if(ed[i]==x)return i;
        return 0;
    }
    void clear(){while(ct)hd[hc(ed[ct--])]=0;}
}ht;
int solve(){
    for(int i=1;i<=n+1;i++)fa[i]=i;
    for(int i=1;i<=n;i++)id1[i]=i;
    sort(id1+1,id1+n+1,cmp_);
    for(int i=1;i<=n;i++)pos[id1[i]]=i;
    for(int i=1;i<=n;i++)edge[i].clear();
    dfs(pos[1]);
    for(int k=m;k>=1;k--){
        // printf("k=%d\n",k);
        // map<ull,int> L,R;
        for(int j=1;j<=n;j++)if(len[id[j]]>=k){
            int x=id[j];
            ull h=H1[x][k-1]<<31|H2[x][k-1];
            // printf("x=%d h=%llu\n",x,h);
            // if(L.find(h)==L.end())L[h]=pos[x];
            // else L[h]=min(L[h],pos[x]);
            // if(R.find(h)==R.end())R[h]=pos[x];
            // else R[h]=max(R[h],pos[x]);
            ht.ins(h,pos[x]);
        }else break;
        for(int j=1;j<=n;j++)if(len[id[j]]>=k){
            int x=id[j],p;
            ull h=h1[x][k-1]<<31|h2[x][k-1];
            // printf("x=%d h=%llu\n",x,h);
            if(p=ht.fd(h)){
                int l=ht.lw[p],r=ht.up[p];
                // printf("x=%d %d %d\n",x,l,r);
                if(fa[pos[x]]==pos[x])edge[pos[x]].emplace_back(l,r);
                else for(int i=get(l);i<=r;i=get(i))dfs(i);
            }
        }else break;
        ht.clear();
        if(get(1)==n+1)return k;
    }
    return 0;
}
int main(){
    // freopen("1.in","r",stdin);
    n=read();
    for(int i=1;i<=n;i++){
        char c=_getchar();
        while(c<'a'||c>'z')c=_getchar();
        while(c>='a'&&c<='z')str[i].push_back(c),c=_getchar();
        m=max(m,len[i]=str[i].size());
    }
    for(int i=1;i<=n;i++)id[i]=i;
    sort(id+1,id+n+1,cmp);
    // cerr<<"time: "<<clock()*1000./CLOCKS_PER_SEC<<"ms"<<endl;
    for(int i=1;i<=n;i++){
        H1[i].resize(len[i]);
        H2[i].resize(len[i]);
        ll now1=0,now2=0;
        for(int j=0;j<len[i];j++){
            int x=str[i][j]-'a'+1;
            H1[i][j]=(now1=(now1*base1+x)%mod1);
            H2[i][j]=(now2=(now2*base2+x)%mod2);
        }
        h1[i].resize(len[i]);
        h2[i].resize(len[i]);
        now1=0,now2=0;
        ll mul1=1,mul2=1;
        for(int j=len[i]-1;j>=0;j--){
            int x=str[i][j]-'a'+1;
            h1[i][len[i]-j-1]=(now1=(now1+x*mul1)%mod1);
            h2[i][len[i]-j-1]=(now2=(now2+x*mul2)%mod2);
            mul1=mul1*base1%mod1,mul2=mul2*base2%mod2;
        }
    }
    // cerr<<"time: "<<clock()*1000./CLOCKS_PER_SEC<<"ms"<<endl;
    int ans=solve();
    // cerr<<"time: "<<clock()*1000./CLOCKS_PER_SEC<<"ms"<<endl;
    for(int i=1;i<=n;i++){
        reverse(str[i].begin(),str[i].end());
        for(int j=0;j<len[i];j++)swap(H1[i][j],h1[i][j]),swap(H2[i][j],h2[i][j]);
    }
    ans=min(ans,solve());
    printf("%d\n",ans);
    // cerr<<cntt<<endl;
    // cerr<<"time: "<<clock()*1000./CLOCKS_PER_SEC<<"ms"<<endl;
    return 0;
}