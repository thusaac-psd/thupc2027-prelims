#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main(){
    int n;
    cin>>n;
    int m=n/2+1;
    cout<<m<<'\n';
    for(int i=1;i<=n-m+1;i++){
        cout<<i<<' '<<i+m-1<<'\n';
    }
    fflush(stdout);
    string s;
    cin>>s;
    s=" "+s;
    if(s[1]=='1'){
        int lst=0;
        for(int i=1;i<=m;i++){
            if(s[i]=='1')
                lst=i;
        }
        cout<<lst<<'\n';
        fflush(stdout);
    }else{
        int lst=0;
        for(int i=m;i>=1;i--){
            if(s[i]=='1')
                lst=i;
        }
        cout<<n-(m-lst)<<'\n';
        fflush(stdout);
    }
    return 0;
}