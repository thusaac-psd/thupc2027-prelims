#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define endl '\n'
template<typename T>
void debug(const char* n,T v){
    const char* e=n;
    while(*e&&*e!=',')++e;
    cout<<string(n,e-n)<<'='<<v<<endl;
}
template<typename T,typename... A>
void debug(const char* n,T v,A... r){
    const char* e=n;
    while(*e&&*e!=',')++e;
    cout<<string(n,e-n)<<'='<<v<<',';
    while(*e&&(*e==','||*e==' '))++e;
    debug(e,r...);
}
#define dbg(...) debug(#__VA_ARGS__,__VA_ARGS__)
int cnt1[30],cnt2[30];
char a[1000010],b[1000010];
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>t;
    while(t--){
        cin>>a>>b;
        int la=strlen(a);
        int lb=strlen(b);
        for(int i=0;i<26;i++)cnt1[i]=cnt2[i]=0;
        for(int i=0;i<la;i++)cnt1[a[i]-'a']++;
        for(int i=0;i<lb;i++)cnt2[b[i]-'a']++;
        int ans=0;
        for(int ch=0;ch<26;ch++)if(cnt1[ch]%2==cnt2[ch]%2)ans++;
        if(ans!=26)cout<<0;
        else cout<<1;
    }
    return 0;
}