#include<bits/stdc++.h>
using namespace std;
int n,m,k;
string s;
int a[100005];
int main() {
    cin>>n;
    m=(n+1)/2;k=n/2;
    cout<<m<<"\n";
    cout.flush();
    for(int i=1;i<=m;i++){
        cout<<i<<' '<<i+k-1<<"\n";
        cout.flush();
    }
    cin>>s;
    for(int i=1;i<=m;i++){
        a[i]=s[i-1]-'0';
    }int l=0,r=0;
    for(int i=1;i<=m;i++){
        if(a[i]){r=i;
            if(!l)l=i;
        }
    }if(l==1){
        cout<<r;
    }else if(r){
        cout<<l+k-1;
    }else cout<<n;
    cout.flush();
    return 0;
}