#include <bits/stdc++.h>
using namespace std;
const int N=4e5+99;
int n, m, a[N];
char s[N];
int main(){
    scanf("%d",&n);
    cout<<(n>>1)+(n&1)<<endl;
    int l=n>>1;
    for(int i=1;i<=l;i++)
        cout<<i<<' '<<i+l-1<<endl;
    if(n&1)cout<<n<<' '<<n<<endl;
    scanf(" %s",s+1);
    for(int i=1;i<=(n>>1);i++)if(s[i]=='1'){
        a[i]++,a[i+l]--;
    }
    if(n&1)if(s[n/2+1]=='1')a[n]++;
    int mx=0,now=n-(n&1);
    for(int i=1;i<=n;i++){
        a[i]+=a[i-1];
        if(a[i]>mx)mx=a[i],now=i;
    }
    cout<<now<<endl;
    return 0;
}