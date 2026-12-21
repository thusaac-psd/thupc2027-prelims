/*
By missFree
*/
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define IO ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
// const int 
int n,m,cnt;
string s;
int main(){
    IO
    cin>>n;
    m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++){
        cout<<i<<" "<<i+m-1<<endl;
    }
    cin>>s;
    for(int i=0;i<=m;i++){
        if(s[i]=='1') cnt++;
    }
    cout<<(s[0]=='0'?m*2-cnt:cnt)<<endl;
    return 0;
}