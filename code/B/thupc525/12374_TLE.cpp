#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
const int N=1.5e5+5,M=1.5e7+5;
struct msg{
    int l,r;
};
vector<msg>f1[N],f2[N];
vector<int>p1[N],p2[N];
vector<ull>h1[N],h2[N];
int n,lth[N],g1[N],g2[N],nw,w1[N],w2[N];
ull pw[M];
string s;
ull gets1(int x,int l,int r){
    return h1[x][r]-h1[x][l-1]*pw[r-l+1];
}
ull gets2(int x,int l,int r){
    return h2[x][r]-h2[x][l-1]*pw[r-l+1];
}
int lcp1(int a,int b,int l1,int r1,int l2,int r2){
    int l=0,r=min(r1-l1+1,r2-l2+1);
    while(l<r){
        int mid=l+r+1>>1;
        if(gets1(a,l1,l1+mid-1)==gets1(b,l2,l2+mid-1))l=mid;
        else r=mid-1;
    }
    return l;
}
int lcp2(int a,int b,int l1,int r1,int l2,int r2){
    int l=0,r=min(r1-l1+1,r2-l2+1);
    while(l<r){
        int mid=l+r+1>>1;
        if(gets2(a,l1,l1+mid-1)==gets2(b,l2,l2+mid-1))l=mid;
        else r=mid-1;
    }
    return l;
}
bool cmp1(int a,int b,int st=1){
    int k=lcp1(a,b,st,lth[a],1,lth[b]);
    if(k==min(lth[a]-st+1,lth[b]))return lth[a]-st+1<lth[b];
    return p1[a][st+k]<p1[b][k+1];
}
bool cmp2(int a,int b,int st=1){
    int k=lcp2(a,b,st,lth[a],1,lth[b]);
    if(k==min(lth[a]-st+1,lth[b]))return lth[a]-st+1<lth[b];
    return p2[a][st+k]<p2[b][k+1];
}
bool cm1(int a,int b){
    return cmp1(a,b);
}
bool cm2(int a,int b){
    return cmp2(a,b);
}
msg fd1(int x,int y,int a,int b){
    int l1=1,r1=y;
    while(l1<r1){
        int mid=l1+r1>>1;
        if(lcp1(x,g1[mid],a,b,1,lth[g1[mid]])>=nw)r1=mid;
        else l1=mid+1;
    }
    int l2=y-1,r2=n;
    while(l2<r2){
        int mid=l2+r2+1>>1;
        if(lcp1(x,g1[mid],a,b,1,lth[g1[mid]])>=nw)l2=mid;
        else r2=mid-1;
    }
    return {l1,r2};
}
msg fd2(int x,int y,int a,int b){
    int l1=1,r1=y;
    while(l1<r1){
        int mid=l1+r1>>1;
        // cerr<<l1<<" "<<r1<<" "<<a<<" "<<b<<endl;
        if(lcp2(x,g2[mid],a,b,1,lth[g2[mid]])>=nw)r1=mid;
        else l1=mid+1;
    }
    int l2=y-1,r2=n;
    while(l2<r2){
        int mid=l2+r2+1>>1;
        if(lcp2(x,g2[mid],a,b,1,lth[g2[mid]])>=nw)l2=mid;
        else r2=mid-1;
    }
    return {l1,r2};
}
set<int>jl;
void dfs1(int x){
    for(int i=lth[x]-nw+1;i>=1&&jl.size();i--){
        int l=1,r=n+1;
        while(l<r){
            int mid=l+r>>1;
            if(cmp1(x,g1[mid],i))r=mid;
            else l=mid+1;
        }
        auto to=fd1(x,l,i,lth[x]);
        while(1){
            auto it=jl.lower_bound(to.l);
            if(it==jl.end()||(*it)>to.r)break;
            int y=*it;
            jl.erase(it);
            dfs1(y);
        }
    }
}
void dfs2(int x){
    for(int i=lth[x]-nw+1;i>=1&&jl.size();i--){
        int l=1,r=n+1;
        while(l<r){
            int mid=l+r>>1;
            if(cmp2(x,g2[mid],i))r=mid;
            else l=mid+1;
        }
        auto to=fd2(x,l,i,lth[x]);
        // cerr<<nw<<" "<<x<<" "<<i<<" "<<l<<" "<<to.l<<" "<<to.r<<endl;
        while(1){
            auto it=jl.lower_bound(to.l);
            if(it==jl.end()||(*it)>to.r)break;
            int y=*it;
            jl.erase(it);
            dfs2(y);
        }
    }
}
bool chk1(int x){
    jl.clear();
    for(int i=2;i<=n;i++)jl.insert(w1[i]);
    dfs1(1);
    return jl.size()==0;
}
bool chk2(int x){
    jl.clear();
    for(int i=2;i<=n;i++)jl.insert(w2[i]);
    dfs2(1);
    return jl.size()==0;
}
bool chk(int x){
    nw=x;
    return chk1(x)&&chk2(x);
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>n;
    pw[0]=1;
    int mx=0;
    for(int i=1;i<M;i++)pw[i]=pw[i-1]*131;
    for(int i=1;i<=n;i++){
        cin>>s;
        lth[i]=s.size();
        mx=max(mx,lth[i]);
        p1[i].push_back(0);
        for(int j=0;j<s.size();j++)p1[i].push_back(s[j]-'a'+1);
        h1[i].push_back(0);
        for(int j=1;j<=s.size();j++){
            ull lst=h1[i].back();
            h1[i].push_back(lst*131+p1[i][j]);
        }
        p2[i]=p1[i];
        reverse(p2[i].begin()+1,p2[i].end());
        h2[i].push_back(0);
        for(int j=1;j<=s.size();j++){
            ull lst=h2[i].back();
            h2[i].push_back(lst*131+p2[i][j]);
        }
    }
    for(int i=1;i<=n;i++)g1[i]=i,g2[i]=i;
    sort(g1+1,g1+n+1,cm1);
    sort(g2+1,g2+n+1,cm2);
    for(int i=1;i<=n;i++)w1[g1[i]]=i,w2[g2[i]]=i;
    int l=0,r=mx;
    while(l<r){
        int mid=l+r+1>>1;
        if(chk(mid))l=mid;
        else r=mid-1;
    }
    cout<<l;
}