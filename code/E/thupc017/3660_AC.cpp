//when you use vector or deque,pay attention to the size of it.
//by OldDriverTree
#include<bits/stdc++.h>
//#include<atcoder/all>
//#include<bits/extc++.h>
#define range(vec) vec.begin(),vec.end()
#define tup array<int,3>
#define P pair<int,int>
#define int long long
#define mid (l+r>>1)
using namespace std;
//using namespace atcoder;
//using namespace __gnu_pbds;
//using mint=modint998244353;
const int N=1e5+2;
char s[N]; int a[N];

int read() {
    int x=0; bool _=true; char c=0;
    while (!isdigit(c) ) _&=(c!='-'),c=getchar();
    while (isdigit(c) ) x=x*10+(c&15),c=getchar();
    return _?x:-x;
}
main()
{
    int n=read(),m=(n+1)/2;
    printf("%lld\n",m);
    for (int i=1;i<=m;i++)
    printf("%lld %lld\n",i,i+(n-1)/2);
    fflush(stdout),scanf("%s",s+1);
    for (int i=1;i<=m;i++) {
        int l=i,r=i+(n-1)/2;
        if (s[i]=='0') a[1]++,a[l]--,a[r+1]++;
        else a[l]++,a[r+1]--;
    }
    for (int i=1;i<=n;i++) a[i]+=a[i-1];
    for (int i=1;i<=n;i++) if (a[i]==m)
    printf("%lld\n",i); fflush(stdout);
    return 0;
}