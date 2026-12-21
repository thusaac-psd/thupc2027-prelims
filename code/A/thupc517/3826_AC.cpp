#include<string>
#include<iostream>
#include<algorithm>
using namespace std;

int T;
int a[30],b[30];
string ans;
string s,t;

void solve(){
    cin>>s>>t;
    for(int i=0;i<s.size();i++){
        a[s[i]-'a']++;
    }
    for(int i=0;i<t.size();i++){
        b[t[i]-'a']++;
    }
    char f='1';
    for(int i=0;i<26;i++){
        if(a[i]%2!=b[i]%2) f='0';
        a[i]=0;b[i]=0;
    }
    ans.push_back(f);
    return ;
}

int main(){
    cin>>T;
    while(T--){
        solve();
    }
    cout<<ans<<endl;

    return 0;
}



