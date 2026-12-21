#include <bits/stdc++.h>
#include <cassert>
using namespace std;

int n;

signed main(){
    ios::sync_with_stdio(0),cin.tie(0);

    cin>>n;

    if (n%2==0){
        cout<<n/2<<endl;
        cout<<1<<' '<<n/2<<endl;
        for (int i=1;i<n/2;++i){
            cout<<n/2+1-i<<' '<<n/2+i;
            cout<<endl;
        }
        string s;
        cin>>s;
        int f=n/2;
        for (int i=1;i<=n/2-1;++i) if (s[i]=='1'){f=i; break;}
        if (s[0]=='0') cout<<n/2+f<<endl;
        else cout<<n/2+1-f<<endl;
    }

    else{
        cout<<(n+1)/2<<endl;
        cout<<1<<' '<<(n+1)/2<<endl;
        cout<<(n+1)/2<<' '<<n<<endl;
        for (int i=1;i+2<=(n+1)/2;++i) cout<<(n+1)/2-i<<' '<<(n+1)/2+i<<endl;
        string s;
        cin>>s;
        int f=(n+1)/2-1;
        for (int i=1;i+2<=(n+1)/2;++i) if (s[i+1]=='1'){f=i; break;}
        if (s[0]=='1' && s[1]=='1') cout<<(n+1)/2<<endl;
        else if (s[0]=='1') cout<<(n+1)/2-f<<endl;
        else cout<<(n+1)/2+f<<endl;
    }

    return 0;
}