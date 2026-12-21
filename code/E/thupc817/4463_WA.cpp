#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin>>n;
    int k=(n+1)/2;
    cout<<k<<endl;
    for(int i=1;i<=k;i++){
        cout<<i<<' '<<i+k-1<<endl;
    }
    string s;
    cin>>s;
    if(n%2==0) s+=(char)(((s[0]-'0')+1)+'0');
    // cout<<s<<'\n';
    s=' '+s;
    if(s[1]=='0'){
        for(int i=1;i<s.size();i++){
            if(s[i]=='1'){
                cout<<i+k-1<<'\n';
                break;
            }
        }
    }
    else{
        for(int i=1;i<s.size();i++){
            if(s[i]=='0'){
                cout<<(i-1)<<'\n';
                break;
            }
        }
    }
    return 0;
}
