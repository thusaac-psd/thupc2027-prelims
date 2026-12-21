#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define infll 0x3f3f3f3f3f3f3f3fll
#define uint unsigned int
#define ulong unsigned long
using namespace std;

int main(){
    // freopen("samples\\xxx\\xxx.in","r",stdin);
    // freopen("samples\\xxx\\xxx.out","w",stdout);
    // freopen("xxx.in","r",stdin);
    // freopen("xxx.out","w",stdout);
    cin.tie(0)->sync_with_stdio(false);
    
    int T;cin>>T;
    while(T--){
        string s,t;cin>>s>>t;

        int bkt1[26]={},bkt2[26]={};
        for(char c:s) bkt1[c-'a']++;
        for(char c:t) bkt2[c-'a']++;

        bool ilg=(s.length()+t.length())&1;
        for(int c=0;c<26;c++) ilg|=((bkt1[c]&1)!=(bkt2[c]&1));
        cout<<!ilg;
    }

    # ifdef KarmaticEnding
    cerr<<"\n\033[1;38;2;234;200;225mUsed time: "<<clock()*1.0/CLOCKS_PER_SEC<<"s.\033[0m\n";
    # endif
    return 0;
}