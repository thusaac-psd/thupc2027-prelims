#include<bits/stdc++.h>
using namespace std;
#define int long long
int n;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>n;cout<<(n+1)/2<<'\n';
    for(int i=1;i<=n/2;i++)cout<<i<<' '<<i+(n/2)-1<<'\n';
    if(n%2==1)cout<<n-1<<' '<<n-1<<'\n';cout.flush();
    string s;cin>>s;s=" "+s;int k=(n+1)/2;
    bool all0=true;for(char c:s)if(c=='1')all0=0;
    if(all0){cout<<n<<'\n';cout.flush();return 0;}
    if(n%2==0){
        if(s[1]=='0'){
            int ans=1;while(ans<k&&s[ans+1]=='0')ans++;
            cout<<ans+n/2<<'\n';cout.flush();
        }else{
            int ans=1;while(ans<k&&s[ans+1]=='1')ans++;
            cout<<ans<<'\n';cout.flush();
        }
    }else{
        if(s[k]=='1'){cout<<n-1<<'\n';cout.flush();return 0;}
        if(s[1]=='0'){
            int ans=1;while(ans<k&&s[ans+1]=='0')ans++;
            cout<<ans+n/2<<'\n';cout.flush();
        }else{
            int ans=1;while(ans<k&&s[ans+1]=='1')ans++;
            cout<<ans<<'\n';cout.flush();
        }
    }
    return 0;
}
/*
1 4
2 5
3 6
4 7
1000 1100 1110 1111
0111 0011 0001 0000

n=9
1 4
2 5
3 6
4 7
8 8

1 5
2 6
3 7
4 8
5 9
*/