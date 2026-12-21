#include<bits/stdc++.h>
#define ll long long
#define db double
#define fi first
#define se second
using namespace std;
int main(){
    int n;
    cin>>n;
    cout<<(n+1)/2<<'\n';
    int op=n&1;
    for(int i=1;i<=n/2;++i){
        cout<<i<<" "<<i+(n/2)-1<<'\n';
    }
    if(op)cout<<n<<" "<<n<<endl;
    cout.flush();
    string s;
    cin>>s;
    int an=0;
    if(s[0]=='1'){
        for(int i=0;i<n/2;++i){
            if(s[i]=='1')an=i+1;
            else break;
        }
        cout<<an<<endl;
    }
    else{
        for(int i=0;i<n/2;++i){
            if(s[i]=='0')an=i+(n/2)+1;
            else break;
        }
        if(n&1){
            if(s[n/2]=='1')an=n;
        }
        cout<<an<<endl;
    }
    
    return 0;
}