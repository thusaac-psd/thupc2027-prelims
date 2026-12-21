#include<bits/stdc++.h>
using namespace std;
int f[30];
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int T; cin>>T;
    while(T--){
        memset(f,0,sizeof(f));
        string a,b; cin>>a>>b;
        for(int i=0;i<a.size();i++) f[a[i]-'a']^=1;
        for(int i=0;i<b.size();i++) f[b[i]-'a']^=1;
        bool valid=1;
        for(int i=0;i<26;i++){
            if(f[i]){
                valid=0; break;
            }
        }
        if(valid) cout<<'1';
        else cout<<'0';
    }
    return 0;
}