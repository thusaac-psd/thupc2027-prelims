#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
    int n;
    cin>>n;
    if(n==1){
        cout<<"0\n1\n"<<flush;
        return 0;
    }
    int k=n/2+n%2;
    cout<<k<<'\n';
    for(int i=1;i<=k;i++){
        cout<<i<<' '<<i+k-1<<'\n';
    }
    cout<<flush;
    string a;
    cin>>a;
    int c=count(a.begin(),a.end(),'1');
    cout<<(a[0]=='1'?c:k+(k-c));
}