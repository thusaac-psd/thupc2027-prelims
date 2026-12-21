#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
    int n;
    cin>>n;
    int m=(n-1)/2+1;
    cout<<m<<endl;
    for(int i=1;i<=m;i++) cout<<i<<" "<<i+m-1<<endl;
    cout.flush();
    string a;
    cin>>a;
    if(a[0]=='1'){
        int cnt=0;
        for(int i=0;i<a.length();i++) if(a[i]=='1') cnt++;
        cout<<cnt<<endl;
    }else if(a.back()=='1'){
        int cnt=0;
        for(int i=0;i<a.length();i++) if(a[i]=='1') cnt++;
        cnt=m-cnt;
        cout<<m+cnt<<endl;
    }else cout<<n<<endl;
    cout.flush();
}