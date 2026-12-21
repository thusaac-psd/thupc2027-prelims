#include<bits/stdc++.h>
#define ll long long
using namespace std;
string a,b;
int A[30],B[30];
void solve(){
    cin>>a>>b;
    memset(A,0,sizeof A),memset(B,0,sizeof B);
    for(int i=0;i<a.size();i++) A[a[i]-'a']++;
    for(int i=0;i<b.size();i++) B[b[i]-'a']++;
    for(int i=0;i<26;i++){
        if(abs(A[i]-B[i])%2){
            cout<<"0";
            return;            
        }
    }
    cout<<"1";
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}