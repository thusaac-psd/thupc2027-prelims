#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+50;
int n,sum[maxn];
string rd;
signed main(){
    cin>>n;
    int m=max(n/2,(int)ceil(log2(n)));
    cout<<m<<"\n";cout.flush();
    for(int i=1;i<=m;i++){
        int r=min(i+m,n);
        cout<<i<<" "<<r<<"\n";cout.flush();
    }
    cin>>rd;rd=" "+rd;
    for(int i=1;i<=m;i++){
        bool type=rd[i]-'0';
        int r=min(i+m,n);
        if(type){
            sum[i]++; sum[r+1]--;
        }
        else{
            sum[1]++; sum[i]--;
            sum[r+1]++; sum[n+1]--;
        }
    }
    for(int i=1;i<=n;i++){
        sum[i]+=sum[i-1];
        if(sum[i]==m){
            cout<<i<<"\n";cout.flush();
            return 0;
        }
    }
    cout<<n+1<<"\n";cout.flush();
    return 0;
}