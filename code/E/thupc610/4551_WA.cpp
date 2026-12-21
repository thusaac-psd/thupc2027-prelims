#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
    cin>>n;
    cout<<n;
    fflush(stdout);
    for(int i=1;i<=n;i++){
        cout<<i<<' '<<i;
        fflush(stdout);
    }
    cin>>s;
    s="*"+s;
    for(int i=1;i<=n;i++){
        if(s[i]=='1'){
            cout<<i;
            fflush(stdout);
            return 0;
        }
    }
    return 0;
}