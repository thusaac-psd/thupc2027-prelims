#include<bits/stdc++.h>
using namespace std;
using ll=long long;
#define all(x) (x).begin(),(x).end()
int T,n;
int cnt[26];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    for(cin>>T;T--;){
        string str;
        cin>>str;
        memset(cnt,0,sizeof cnt);
        for(char c:str){
            cnt[c-'a']++;
        }
        cin>>str;
        for(char c:str){
            cnt[c-'a']--;
        }
        bool flag=1;
        for(int i=0;i<26;i++){
            flag&=cnt[i]%2==0;
        }
        cout<<flag;
    }
    cout<<endl;
    return 0;
}