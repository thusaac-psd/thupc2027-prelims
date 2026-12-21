#include<bits/stdc++.h>
using namespace std;

int main(){
    // ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int n; cin>>n; int k=n+1>>1;
    cout<<k<<endl;
    for(int i=1;i<=k;i++){
        cout<<i<<' '<<i+k-1<<endl;
    }
    string s; cin>>s;
    if(s.find('1')==string::npos){
        cout<<n<<endl;
    }else if(s.find('0')==string::npos){
        cout<<k<<endl;
    }else if(s[0]=='1'){
        int u=s.find('0');
        cout<<u<<endl;
    }else{
        int u=s.find('1');
        cout<<u+k<<endl;
    }
    return 0;
}