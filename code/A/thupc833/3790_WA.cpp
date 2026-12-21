#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int t[30],n,m;
char a[N],b[N];
void work(){
    for(int i=0;i<26;i++)t[i]=0;
    cin>>(a+1)>>(b+1);
    n=strlen(a+1),m=strlen(b+1);
    if((n&1)!=(m&1)){cout<<'0';return;}
    for(int i=1;i<=n;i++)t[a[i]-'a']++;
    for(int i=1;i<=n;i++)t[b[i]-'a']--;
    for(int i=0;i<26;i++)
        if(abs(t[i])&1){cout<<'0';return;}
    cout<<'1';
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0);
    int _;cin>>_;
    while(_--)work();
    return 0;
}