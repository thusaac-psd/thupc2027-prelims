#include<bits/stdc++.h>
using namespace std;
int t;
string a,b;
int cnt1[30],cnt2[30];
int main(){
    cin>>t;
    while(t--){
        int flag=1;
        for(int i=0;i<=26;i++){
            cnt1[i]=cnt2[i]=0;
        }
        cin>>a>>b;
        for(int i=0;i<a.length();i++){
            cnt1[a[i]-'a']++;
        }
        for(int i=0;i<b.length();i++){
            cnt2[b[i]-'a']++;
        }
        for(int i=0;i<26;i++){
            if(cnt1[i]%2!=cnt2[i]%2){
                flag=0;
                break;
            }
        }
        cout<<flag;
    }
    return 0;
}