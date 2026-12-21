#include<bits/stdc++.h>
using namespace std;
int t;
string a,b;
int cnt[30][2];
int main(){
    cin>>t;
    while(t--){
        bool flag=true;
        cin>>a>>b;
        for(int i=0;i<26;++i) cnt[i][0]=cnt[i][1]=0;
        for(auto c:a) cnt[c-'a'][0]++;
        for(auto c:b) cnt[c-'a'][1]++;
        for(int i=0;i<26;++i){
            if(cnt[i][0]%2!=cnt[i][1]%2){
                flag=false;
                break;
            }
        }
        if(flag) cout<<1;
        else cout<<0;
    }
    return 0;
}