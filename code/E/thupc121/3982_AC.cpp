#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pi=pair<int,int>;
#define fi first
#define se second
template<typename T>void debug(char *s,T x){cerr<<s<<" = "<<x<<'\n';}
template<typename T,typename ...Ar>void debug(char*s,T x,Ar...y) {
    int dep=0;
    while(*s!=','||dep)dep+=(*s=='('?1:*s==')'?-1:0),cerr<<*s++;
    cerr<<" = "<<x<<", ",debug(s+1,y...);
}
#define gdb(...) debug((char*)#__VA_ARGS__,__VA_ARGS__)
const int N=2e5+5;
int main() {
    #ifndef ONLINE_JUDGE
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    #endif
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    cin>>n;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;i++) {
        cout<<i<<" "<<i+(n-1)/2<<endl;
    }
    string s;
    cin>>s,s=' '+s;
    if(s[1]=='0') {
        for(int i=2;i<=(n+1)/2;i++) {
            if(s[i]=='1') {
                cout<<i+(n-1)/2<<endl;
                return 0;
            }
        }
        cout<<n<<endl;
    }else {
        for(int i=2;i<=(n+1)/2;i++) {
            if(s[i]=='0') {
                cout<<i-1<<endl;
                return 0;
            }
        }
        cout<<(n+1)/2<<'\n';
    }
    return 0;
}