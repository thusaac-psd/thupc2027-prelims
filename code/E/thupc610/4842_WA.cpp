#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
    cin>>n;
    cout<<n-1<<endl;
    fflush(stdout);
    for(int i=1;i<=n-1;i++){
        cout<<i<<' '<<i<<endl;
        fflush(stdout);
    }
    cin>>s;
    s="*"+s;
    for(int i=1;i<=n-1;i++){
        if(s[i]=='1'){
            cout<<i<<endl;
            fflush(stdout);
            return 0;
        }
    }
    cout<<n<<endl;
    fflush(stdout);
    return 0;
}