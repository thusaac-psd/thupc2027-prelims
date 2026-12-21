#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
const int maxn=1e5+5;
struct query{
    int l,r;
    query(){}
    query(int a,int b):l(a),r(b){}
}a[maxn];
int cnt;
int id[30][maxn<<2],L[maxn<<2],R[maxn<<2],now[30];
inline void solve(int dep,int k,int l,int r){
    id[dep][++now[dep]]=k,L[k]=l,R[k]=r;
    if(l==r)return;
    int mid=(l+r)>>1;
    solve(dep+1,k<<1,l,mid),solve(dep+1,k<<1|1,mid+1,r);
}
int n;
char s[maxn];
inline void MyDearMoments(){
    scanf("%d",&n);
    solve(0,1,1,n);
    for(int i=0;i<30;++i)if(now[i]){
        for(int j=2;j<=now[i];j+=4){
            if(!id[i][j+1]){
                a[++cnt]=query(L[id[i][j]],R[id[i][j]]);
            }
            else{
                a[++cnt]=query(L[id[i][j]],R[id[i][j+1]]);
            }
        }
    }
    printf("%d\n",cnt);
    for(int i=1;i<=cnt;++i)printf("%d %d\n",a[i].l,a[i].r);
    fflush(stdout);
    scanf("%s",s+1);
    int l=1,r=n;
    for(int i=1;i<=cnt;++i){
        if(s[i]=='1')l=max(l,a[i].l),r=min(r,a[i].r);
        else{
            if(a[i].l-1>=l)r=min(r,a[i].l-1);
            else if(a[i].r+1<=r)l=max(l,a[i].r+1);
            // else assert(0);
        }
        // printf("%d %d\n",l,r),fflush(stdout);
    }
    // assert(l==r);
    printf("%d\n",l);
}
int main(){
    return MyDearMoments(),0;
}