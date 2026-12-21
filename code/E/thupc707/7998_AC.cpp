#include<bits/stdc++.h>
using namespace std;

int n;

struct node {
    int sum,lz,l,r;
}t[400010];

void build(int rt,int l,int r)
{
    if(l==r)
    {
        t[rt]={0,0,l,r};
        return;
    }
    int mid=l+r>>1;
    build(rt<<1,l,mid);
    build(rt<<1|1,mid+1,r);
    t[rt]={0,0,l,r};
}

void add(int rt,int l,int r)
{
    if(t[rt].l>=l&&t[rt].r<=r)
    {
        t[rt].lz++;
        return;
    }
    int mid=t[rt].l+t[rt].r>>1;
    if(r<=mid) add(rt<<1,l,r);
    else if(l>mid) add(rt<<1|1,l,r);
    else { add(rt<<1,l,r); add(rt<<1|1,l,r); }
    t[rt].sum=t[rt<<1].sum+t[rt<<1|1].sum+t[rt<<1].lz+t[rt<<1|1].lz;
}

int find(int rt,int val)
{
    if(t[rt].l==t[rt].r&&t[rt].l==val)return t[rt].sum+t[rt].lz;
    int mid=t[rt].l+t[rt].r>>1;
    if(val<=mid) return find(rt<<1,val)+t[rt].lz;
    else return find(rt<<1|1,val)+t[rt].lz;
}

int x[100010],y[100010];

int main()
{
    cin >> n;
    int len=n>>1;
    for(int i=1;i<=n-len;i++)x[i]=i,y[i]=i+len-1;
    cout << n-len << endl;
    for(int i=1;i<=n-len;i++)cout << x[i] << ' ' << y[i] << endl;
    string s;
    cin >> s;
    s="_"+s;
    build(1,1,n);
    for(int i=1;i<=n-len;i++)
    {
        if(s[i]=='0')add(1,x[i],y[i]);
        else {
            if(x[i]!=1)add(1,1,x[i]-1);
            if(y[i]!=n)add(1,y[i]+1,n);
        }
    }
    for(int i=1;i<=n;i++)
    {
        if(find(1,i)==0)
        {
            cout << i << endl;
            return 0;
        }
    }
    return 0;
}
//00100000