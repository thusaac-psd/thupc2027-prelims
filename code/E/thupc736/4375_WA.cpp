#include <bits/stdc++.h>
#define int long long
#define sor(i, l, r) for (int i = (l); i <= (r); ++i)
#define sir(i, l, r) for (int i = (l); i < (r); ++i)
#define ros(i, r, l) for (int i = (r); i >= (l); --i)
using namespace std;
namespace Eaux {
    constexpr const int P = 998244353;
    int T;
    void work() {
        int n;
        cin>>n;
        if(n==1){
            cout<<1<<endl;
            return ;
        }
        vector<pair<int,int> > a(n/2+1);
        cout<<n/2<<endl;
        sor(i,1,n/2){
            cout<<i<<" "<<i+(n+1)/2-1<<endl;
        }
        string s;
        cin>>s;
        int f=0;
        if(s[0]=='0'){    
            sor(i,0,n/2-1) if(s[i]=='1'){f=i+(n+1)/2;break;}
        }
        else{
            sor(i,0,n/2-1) if(s[i]=='0'){f=i;break;}
        }
        cout<<f<<endl;
    }
}
void file(const string &s) {
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}
signed main() {
    // file("test");
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    return Eaux::work(), 0;
}
