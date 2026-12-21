#include<bits/stdc++.h>
using namespace std;
int n,m,k;
string a;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    cin>>n;
    m=(n+1)/2;k=n/2;
    cout<<m<<"\n";
    for(int i=1;i<=m;i++){
        cout<<i<<' '<<i+k-1<<"\n";
    }cout.flush();
    cin>>a;int l=0,r=0;
    for(int i=1;i<=m;i++){
        if(a[i]=='1'){r=i;
            if(!l)l=i;
        }
    }if(l==1){
        cout<<r;
    }else if(r){
        cout<<l+k-1;
    }else cout<<n;
    return 0;
}