#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
int T,n,m;
int L[101000],R[101000];
signed main(){
    // ios::sync_with_stdio(0);
    // cin.tie(0),cout.tie(0);
    cin>>n;
    if(n==1){
        cout<<0<<'\n';
        cout<<"1\n";
        return 0;
    }
    cout<<(n+1)/2<<"\n";
    for(int i=1;i<=(n+1)/2;i++){
        cout<<n-i+1-(n+1)/2+1<<' '<<n-i+1<<'\n';
        L[i]=n-i+1-(n+1)/2+1,R[i]=n-i+1;
    }
    cout.flush();
    string s;
    cin>>s;
    s=' '+s;
    int N=(n+1)/2;
    int fl=0,lf=0;
    for(int i=1;i<=N;i++){
        if(s[i]=='1') fl=1;
        if(s[i]=='0') lf=1;
    }
    if(fl==0){
        cout<<1<<endl;
        return 0;
    }
    else if(lf==0){
        cout<<(n+2)/2<<'\n';
        return 0;
    }
    else{
        if(s[1]=='0'){
            for(int i=1;i<=N;i++){
                if(s[i]=='1'){
                    cout<<L[i]<<'\n';
                    return 0;
                }
            }
        }
        else{
            for(int i=N;i>=1;i--){
                if(s[i]=='1'){
                    cout<<R[i]<<'\n';
                    return 0;
                }
            }
        }
    }
    return 0;
}