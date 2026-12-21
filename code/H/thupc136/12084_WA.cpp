#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
    int t=0,f=1; char ch=getchar();
    while(ch>'9'||ch<'0')f=(ch=='-'?-1ll:1ll),ch=getchar();
    while(ch<='9'&&ch>='0')t=1ll*(t<<3)+(t<<1)+ch-'0',ch=getchar();
    return 1ll*t*f;
}
const int N=2e6+5;
int T,n,a[N],ans,f[N];
vector<int> v[N];
int dfs(int x,int fa){
    int sum=0,maxn=0;
    for(int i:v[x]){
        if(i==fa)continue;
        int fv=dfs(i,x);
        if(a[x]>0&&fv>0){
            maxn=max(maxn,fv);
            if(fv>a[x])ans+=fv-a[x];
        }else if(a[x]<0&&fv<0){
            maxn=max(maxn,-fv);
            if(fv<a[x])ans+=a[x]-fv;
        }
        else sum+=abs(fv);
    }
    // if(sum>0){
    //     if(a[x]>0){
    //         int need=max(a[x],maxn);
    //         if(sum>need)ans+=sum-need;
    //     }else ans+=sum;
    // }else if(sum<0){
    //     if(a[x]<0){
    //         int need=max(-a[x],maxn);
    //         if(-sum>need)ans+=(-sum)-need;
    //     }else ans-=sum;
    // }
    // if(a[x]>0)return max(a[x],maxn);
    // else if(a[x]<0)return -max(-a[x],maxn);
    // else return sum;
    ans+=sum;
    if(a[x]>0){
        if(a[x]>=maxn){
            ans+=sum;
            return a[x]-sum;
        }else{
            for(int i:v[x]){
                if(i==fa)continue;
                if(f[i]>a[x])ans+=f[i]-a[x];
            }
            return maxn;
        }
    }else if(a[x]<0){
        if(-a[x]>=maxn){
            ans+=sum;
            return a[x]+sum;
        }else {
            for(int i:v[x]){
                if(i==fa)continue;
                if(f[i]<a[x])ans+=a[x]-f[i];
            }
            return -maxn;
        }
    }else{
        return 0;
    }
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
    T=read();
    while(T--){
        n=read();
        ans=0;
        for(int i=1;i<=n;i++)v[i].clear(),f[i]=0;
        for(int i=1;i<=n;i++)a[i]=read();
        for(int i=1;i<n;i++){
            int x=read(),y=read();
            v[x].push_back(y);
            v[y].push_back(x);
        }
        ans+=abs(dfs(1,0));
        cout<<ans<<"\n";
    }
	return 0;
}
/*

2 
4 
0 1 1 1 
1 2 
1 3 
1 4 
5 
2 -1 0 2 1 
1 2 
1 3 
3 4 
3 5 

7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4

*/