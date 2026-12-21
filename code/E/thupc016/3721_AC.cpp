#include<bits/stdc++.h>
using namespace std;
const int maxn=100010;
int n,m;
int L[maxn],R[maxn];
int main(){
    cin>>n;
    m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++){
        L[i]=i;
        R[i]=m+i-1;
        cout<<L[i]<<' '<<R[i]<<endl;
    }
    string S;cin>>S;
    // cerr<<"S="<<S<<endl;cerr<<"m="<<m<<endl;
    for(int i=0;i<m-1;i++){
        // cerr<<"i="<<i<<endl;
        if(S[i]=='0'&&S[i+1]=='1'){
            cout<<i+m+1<<endl;
            return 0;
        }
        if(S[i]=='1'&&S[i+1]=='0'){
            cout<<i+1<<endl;
            return 0;
        }
    }
    if(S[0]=='0')cout<<n<<endl;
    else cout<<m<<endl;
}
/*
m=4
12345678
[1,4]
[2,5]
[3,6]
[4,7]
*/