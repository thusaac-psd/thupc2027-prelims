#include<bits/stdc++.h>
using namespace std;
int main(){
    int _=1;
//    cin>>_;
    while(_--){
        int n,cnt=0;
        cin>>n;
        cout<<(n+1)/2<<endl;
        for(int i=1;i<=(n+1)/2;i++){
            cout<<i<<' '<<i+n/2<<endl;
        }
        string s;
        cin>>s;
        for(auto x:s)cnt+=x-48;
        if(s[0]=='1')cout<<cnt<<endl;
        else cout<<n-cnt+1<<endl;
    }
    return 0;
}