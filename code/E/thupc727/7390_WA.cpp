#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+50;
int n,sum[maxn];
string rd;
signed main(){
    //ios::sync_with_stdio(0);
    //cin.tie(0);cout.tie(0);
    cin>>n;
    int m=max(n/2,(int)ceil(log2(n)));
    cout<<m<<"\n";cout.flush();
    for(int i=1;i<=m;i++) cout<<i<<" "<<min(i+m,n)<<"\n",cout.flush();
    cin>>rd;rd=" "+rd;
    for(int i=1;i<=m;i++){
        bool type=rd[i]-'0';
        if(type) sum[i]++,sum[min(i+m,n)+1]--;
        else sum[0]++,sum[i]--,sum[min(i+m,n)+1]++,sum[n+1]--;
    }
    for(int i=1;i<=m;i++){
        sum[i]+=sum[i-1];
        if(sum[i]==m){
            cout<<i<<"\n";
            cout.flush();
            return 0;
        }
    }
    cout<<n+1<<"\n";
    cout.flush();
    return 0;
}