#include<bits/stdc++.h>
#define LL long long
#define fi first
#define se second
using namespace std;

int n,l[110],m,r[110];
bool vis[110];

bool check(){
    for(int i=1;i<=n;i++){
        int l1=n,r1=1,l2=1,r2=n;
        for(int j=1;j<=m;j++)
            if(l[j]<=i&&i<=r[j])l2=max(l2,l[j]),r2=min(r2,r[j]);
            else l1=min(l1,l[j]-1),r1=max(r1,r[j]+1);
        int c=0,k;
        // printf("%d %d %d %d %d\n",i,l1,r1,l2,r2);
        for(int j=1;j<=n;j++)if((j<=l1||j>=r1)&&l2<=j&&j<=r2)c++,k=j;
        if(c!=1||k!=i)return 0;
    }
    return 1;
}
void dfs(int i){
    if(i>m){
        if(check()){
            for(int j=1;j<=m;j++)printf("%d %d\n",l[j],r[j]);
            puts("");
            exit(0);
        }
        return;
    }
    for(l[i]=1;l[i]<=n;l[i]++)
        for(r[i]=l[i];r[i]<=n;r[i]++)
            dfs(i+1);
}

signed main(){
    // freopen(".in","r",stdin);
    // freopen("a.out","w",stdout);
    // n=10;m=5;
    // dfs(1);
    scanf("%d",&n);
    if(n==1)return puts("0"),fflush(stdout),0;
    printf("%d\n",m=(n+1)/2);fflush(stdout);
    if(n&1){
        printf("1 %d\n",n/2);fflush(stdout);
        for(int i=n/2+1;i<n;i++)printf("%d %d\n",i-n/2,i),fflush(stdout);
    }else{
        for(int i=n/2;i<n;i++)printf("%d %d\n",i-n/2+1,i),fflush(stdout);
    }
    return 0;
}