#include <iostream>
using namespace std;
int c1[26],c2[26];
int main() {
    int t;cin>>t;
    while(t--){
        string a,b;cin>>a>>b;
        int cnt=0;
        for(int i=0;i<26;i++) c1[i]=c2[i]=0;
        for(int i=0;i<a.size();i++) c1[a[i]-'a']^=1;
        for(int i=0;i<b.size();i++) c2[b[i]-'a']^=1;
        for(int i=0;i<26;i++) cnt+=(c1[i]==c2[i]);
        if(cnt==26) cout<<1;
        else cout<<0;
    }
    return 0;
}
