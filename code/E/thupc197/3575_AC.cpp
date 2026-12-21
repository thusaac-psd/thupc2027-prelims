#include <bits/stdc++.h>
#define N 100010
using namespace std;
int n,m,sum[N];
int main(){
    cin>>n;
    m=(n+1)/2;
    cout<<m<<'\n';
    for(int i=1;i<=m;i++) cout<<i<<" "<<i+m-1<<'\n';
    fflush(stdout);
    string s;
    cin>>s;
    for(int i=1;i<=m;i++){
        if(s[i-1]=='1') sum[i]++,sum[i+m]--;
        else{
            sum[1]++,sum[i]--;
            sum[i+m]++,sum[n+1]--;
        }
    }
    for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
    for(int i=1;i<=n;i++) if(sum[i]==m){
        cout<<i<<'\n';
    }
    fflush(stdout);
    return 0;
}