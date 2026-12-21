#include<bits/stdc++.h>
using namespace std;
int n;
struct node{
    int l,r;
};
vector <node> ask;
struct TREE{
    int l,r,w,lazy;
}t[500010];
void build(int p,int l,int r)
{
    t[p].l=l;t[p].r=r;
    if(t[p].l==t[p].r)
    {
        t[p].w=l;
        t[p].lazy=0;
        return ;
    }
    int mid=(l+r)>>1;
    build(2*p,l,mid);
    build(2*p+1,mid+1,r);
    t[p].w=min(t[2*p].w,t[2*p+1].w);
}
void pushdown(int p)
{
    if(t[p].lazy)
    {
        t[2*p].w=1e9;
        t[2*p+1].w=1e9;
        t[2*p].lazy=1;
        t[2*p+1].lazy=1;
        t[p].lazy=0;
    }
}
void modify(int p,int x,int y)
{
    if(x>y) return ;
    if(x<=t[p].l && t[p].r<=y)
    {
        t[p].w=1e9;
        t[p].lazy=1;
        return ;
    }
    pushdown(p);
    int mid=(t[p].l+t[p].r)>>1;
    if(x<=mid) modify(2*p,x,y);
    if(y>mid) modify(2*p+1,x,y);
    t[p].w=min(t[2*p].w,t[2*p+1].w);
}
int query(int p,int x,int y)
{
    if(x<=t[p].l && t[p].r<=y)
    {
        return t[p].w;
    }
    pushdown(p);
    int mid=(t[p].l+t[p].r)>>1,ans=1e9;
    if(x<=mid) ans=min(ans,query(2*p,x,y));
    if(y>mid) ans=min(ans,query(2*p+1,x,y));
    return ans;
}
int main()
{
    cin>>n;
    int l=1,r=(n+1)/2;
    ask.push_back({0,0});
    for(int i=1;i<=(n+1)/2;i++)
    {
        ask.push_back({l,r});
        l++;r++;
    }
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;i++) cout<<ask[i].l<<" "<<ask[i].r<<endl;
    string f;
    cin>>f;
    f=" "+f;
    build(1,1,n);
    for(int i=1;i<=(n+1)/2;i++)
    {
        if(f[i]=='0') modify(1,ask[i].l,ask[i].r);
        else modify(1,1,ask[i].l-1),modify(1,ask[i].r+1,n);
    }
    cout<<query(1,1,n)<<endl;
    return 0;
}