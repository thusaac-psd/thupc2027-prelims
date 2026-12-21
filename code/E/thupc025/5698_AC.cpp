#include <bits/stdc++.h>
using namespace std;
#define N 100005
int n,vis[N];string s;
vector<pair<int,int>>p;
struct node{
    int tl,tr,v,lz=0;
}t[4*N];
inline void build(int i,int l,int r){
    t[i].tl=l,t[i].tr=r;
    if(l==r){t[i].v=0;return;}
    int mid=(l+r)>>1;
    build(2*i,l,mid);
    build(2*i+1,mid+1,r);
    t[i].v=t[2*i].v+t[2*i+1].v;
}
inline void pushdown(int i){
    if(t[i].lz==0)return;
    t[2*i].v=t[i].lz*(t[2*i].tr-t[2*i].tl+1);
    t[2*i+1].v=t[i].lz*(t[2*i+1].tr-t[2*i+1].tl+1);
    t[2*i].lz=t[i].lz;
    t[2*i+1].lz=t[i].lz;
    t[i].lz=0;
}
inline void assign(int i,int l,int r,int w){
    if(t[i].tl>r || t[i].tr<l)return;
    if(t[i].tl>=l && t[i].tr<=r){
        t[i].v=w*(t[i].tr-t[i].tl+1);
        t[i].lz=w;
        return;
    }
    pushdown(i);
    assign(2*i,l,r,w);
    assign(2*i+1,l,r,w);
    t[i].v=t[2*i].v+t[2*i+1].v;
}
inline int ask(int i,int l){
    if(t[i].tl>l || t[i].tr<l)return 0;
    if(t[i].tl==t[i].tr)return t[i].v;
    pushdown(i);
    return ask(2*i,l)+ask(2*i+1,l);
}
int main(){
    cin>>n;build(1,1,n);p.push_back({1,n/2});
    for(int i=2,j=n-1;i<=j;i++,j--)p.push_back({i,j});
    cout<<p.size()<<'\n';
    for(pair<int,int>x:p)cout<<x.first<<' '<<x.second<<'\n';
    cout.flush();cin>>s;
    for(int i=0;i<(int)p.size();i++){
        if(s[i]=='0'){
            assign(1,p[i].first,p[i].second,1);
        }
        else{
            if(p[i].first>1)assign(1,1,p[i].first-1,1);
            if(p[i].second<n)assign(1,p[i].second+1,n,1);
        }
    }
    for(int i=1;i<=n;i++)if(!ask(1,i))cout<<i<<'\n';
    cout.flush();
    return 0;
}