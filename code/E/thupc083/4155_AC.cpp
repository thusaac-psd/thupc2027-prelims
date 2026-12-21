#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main(){
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<'\n';
    for(int i=1;i<=m;i++){
        cout<<i<<' '<<i+m-1<<'\n';
    }
    fflush(stdout);
    string s;
    cin>>s;
    s=" "+s;
    int fg=0;
    for(int i=1;i<=m;i++){
        if(s[i]=='1')
            fg=1;
    }
    if(!fg){
        cout<<n<<'\n';
        fflush(stdout);
        return 0;
    }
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
        cout<<n-(m-lst)-(n%2==0)<<'\n';
        fflush(stdout);
    }
    return 0;
}