#include<bits/stdc++.h>
using namespace std;

#define ll long long
// #define endl "\n"
#define ld long double
#define dot(x) fixed<<setprecision(x)
#define foru(a,b,c) for(ll a=b;a<=c;a++)



int main(){
    ll n,m,sum=0;
    cin>>n;
    cout<<(n+1)/2<<endl;
    // cout.flush();
    foru(i,1,(n+1)/2){
        cout<<i<<" "<<i+(n+1)/2-1<<endl;
    }
    string s;
    cin>>s;
    foru(i,0,(n+1)/2-1){
        sum+=s[i]-'0';
    }
    if(s[0]=='1'){
        cout<<sum<<endl;
    }else{
        cout<<((n+1)/2)*2-sum<<endl;
    }
    return 0;
}