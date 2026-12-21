#include<bits/stdc++.h>
using namespace std;
int cnt[26],ans;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int _=1;
    cin>>_;
    while(_--){
        string a,b;
        cin>>a>>b;
        sort(a.begin(),a.end());
        sort(b.begin(),b.end());
        for(auto x:a)cnt[x-97]++;
        for(auto x:b)cnt[x-97]++;
        ans=1;
        for(int i=0;i<26;i++){
            if(cnt[i]&1)ans=0;
            cnt[i]=0;
        }
        cout<<ans;
    }
    cout<<'\n';
    return 0;
}