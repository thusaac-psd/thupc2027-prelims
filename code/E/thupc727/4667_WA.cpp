#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e5+50;
int n,sum[maxn];
string rd;
signed main(){
    //ios::sync_with_stdio(0);
    //cin.tie(0);cout.tie(0);
    cin>>n;n--;
    cout<<(n+1)/2<<"\n";cout.flush();
    for(int i=1;i<=(n+1)/2;i++) cout<<i<<" "<<i+n/2<<"\n",cout.flush();
    cin>>rd;rd=" "+rd;
    for(int i=1;i<=(n+1)/2;i++){
        bool type=rd[i]-'0';
        if(type) sum[i]++,sum[i+n/2+1]--;
        else sum[0]++,sum[i]--,sum[i+n/2+1]++,sum[n+1]--;
    }
    for(int i=1;i<=n+1;i++){
        sum[i]+=sum[i-1];
        if(sum[i]==(n+1)/2){
            cout<<i<<"\n";
            cout.flush();
            return 0;
        }
    }
    cout<<n+1<<"\n";
    cout.flush();
    return 0;
}
//g++ 20261213.cpp -o 20261213 -O2 -Wall
//./20261213