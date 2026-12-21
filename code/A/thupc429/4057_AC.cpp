#include<bits/stdc++.h>
using namespace std;
void solve(){
    string a,b;
    cin>>a>>b;
    int A[30]={0,},B[30]={0,};
    int la=a.length(),lb=b.length();
    for(int i=0;i<la;i++){
        A[a[i]-'a'+1]++;
    }
    for(int i=0;i<lb;i++){
        B[b[i]-'a'+1]++;
    }
    for(int i=1;i<=26;i++){
        if(A[i]%2!=B[i]%2){
            cout<<"0";
            return;
        }
    }
    cout<<"1";
}
int main(){
    int T;cin>>T;
    for(int _=1;_<=T;_++){
        solve();
    }
    return 0;
}