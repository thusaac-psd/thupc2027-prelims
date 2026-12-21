#include <bits/stdc++.h>
#include <cassert>
using namespace std;

int T;
int cnt[128];

signed main(){
    ios::sync_with_stdio(0),cin.tie(0);

    cin>>T;

    while (T--){
        string a,b;
        cin>>a>>b;
        for (int i=0;i<=26;++i) cnt[i]=0;
        for (int i=0;i<(int)a.length();++i) cnt[a[i]-'a']^=1;
        for (int i=0;i<(int)b.length();++i) cnt[b[i]-'a']^=1;
        int ok=1;
        for (int i=0;i<26;++i) if (cnt[i]) ok=0;
        cout<<ok;
    }

    return 0;
}