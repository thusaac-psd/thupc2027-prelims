#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin>>n;
    int k=(n+1)/2;
    cout<<k<<endl;
    for(int i=1;i<=k;i++){
        cout<<i<<' '<<i+(n-k)<<endl;
    }
    string s;
    cin>>s;
    s=' '+s;
    if(s[0]=='0'){
        for(int i=1;i<=k;i++){
            if(s[i]=='1'){
                cout<<i+(n-k)<<'\n';
                break;
            }
        }
    }
    else{
        for(int i=1;i<=k;i++){
            if(s[i]=='0'){
                cout<<(i-1)<<'\n';
                break;
            }
        }
    }
    return 0;
}
