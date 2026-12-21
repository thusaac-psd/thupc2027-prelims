/*
By missFree
*/
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define IO ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
// const int
int T;
string a,b;
int cnt1[30],cnt2[30];
int main(){
    IO
    cin>>T;
    while(T--){
        cin>>a>>b;
        // if(a.length()<b.length()) swap(a,b);
        // if((a.length()-b.length())%2) {
        //     cout<<0;
        //     continue;
        // }
        for(int i=0;i<a.length();i++){
            cnt1[a[i]-'a']++;
        }
        for(int i=0;i<b.length();i++){
            cnt2[b[i]-'a']++;
        }
        int ans=1;
        for(int i=0;i<26;i++){
            if((cnt1[i]%2)^(cnt2[i]%2)) ans=0;
            cnt1[i]=cnt2[i]=0;
        }
        cout<<ans;
    }
    return 0;
}