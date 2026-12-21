#include<bits/stdc++.h>
using namespace std;
const int N=500005;
#define ull unsigned long long
ull val[N],pre[N];
main(){
    int n;
    cin>>n;
    cout<<(n+1)/2<<endl,val[0]=998244353;
    for(int i=1;i<=(n+1)/2;i++)cout<<i<<' '<<i+((n-1)/2)<<endl,val[i]=((val[i-1]<<17)^(val[i-1]>>3))+23333+val[i-1]*76543,pre[i]^=val[i],pre[(i+(n+1)/2)]^=val[i];
    for(int i=1;i<=n;i++)pre[i]^=pre[i-1];
    ull hsh=0;
    string s;
    cin>>s;
    for(int i=0;i<s.size();i++)if(s[i]=='1')hsh^=val[i+1];
    for(int i=1;i<=n;i++)if(pre[i]==hsh){
        cout<<i<<endl;
        return 0;
    }
//    cerr<<L<<' '<<R<<endl;
}