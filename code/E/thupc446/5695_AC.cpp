#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+5;
int n,m;
int read(){
    int w=0,f=1;
    char c=getchar();
    while (c>'9'||c<'0'){
        if (c=='-') f=-1;
        c=getchar();
    }
    while (c>='0'&&c<='9'){
        w=(w<<3)+(w<<1)+(c^48);
        c=getchar();
    }
    return w*f;
}
struct node{
    int l,r;
    node (int l=0,int r=0)
        :l(l),r(r){}
}jl[N];
int jtot;
void solve(int l,int r){
    if (r-l+1<=2) return;
    int mid=(l+r)>>1;
    int len=r-l+1;
    if (len%2==0&&(r-mid)%2==1) mid++;
	int llen=mid-l+1,rlen=r-mid;
    int lmid=(l+mid)>>1,rmid=(mid+1+r)>>1;
    if (llen>2&&llen%2==0&&(mid-lmid)%2==1) lmid++;
    if (rlen>2&&rlen%2==0&&(r-rmid)%2==1) rmid++;
    cout<<lmid+1<<" "<<rmid<<"\n";
    jl[++jtot]=node(lmid+1,rmid);
    cout.flush();
    solve(l,mid),solve(mid+1,r);
}
string s;
int now,ans;
void solve2(int l,int r){
    ++now;
    if (l==r){ans=l;return;}
    while (now<jtot&&(jl[now+1].r<l||jl[now+1].l>r)) ++now;
    if (jl[now+1].l<l){
        if (s[now]=='0') solve2(jl[now+1].r+1,r);
        else solve2(l,jl[now+1].r);
    }else{
        if (s[now]=='0') solve2(l,jl[now+1].l-1);
        else solve2(jl[now+1].l,r);
    }
}
int main(){
    cin>>n;
    m=(n+1)/2;
    cout<<m<<"\n";
    cout.flush();
    int mid=(1+n)/2;
    if (n%2==0&&n>2&&(n-mid)%2==1) ++mid;
    cout<<1<<" "<<mid<<"\n";
    jl[++jtot]=node(1,mid);
    cout.flush();
    solve(1,n);    
    cin>>s;now=0;
    if (s[0]=='1') solve2(1,mid);
    else solve2(mid+1,n);
    cout<<ans<<"\n";
    cout.flush();
    return 0;
}