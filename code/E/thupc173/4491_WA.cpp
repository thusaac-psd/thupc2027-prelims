#include<bits/stdc++.h>
using namespace std;
main(){
    int n;
    cin>>n;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;i++)cout<<i<<' '<<i+((n-1)/2)<<endl;
    /*
    1 2
    2 3

    1 2
    2 4
    4 5

    1 3
    2 4
    3 5
    */
    int R=0x3f3f3f3f,L=0xc0c0c0c0;
    string s;
    cin>>s;
    for(int i=0;i<s.size();i++){
        int dl=i+1,dr=dl+(n-1)/2;
        if(s[i]=='1')L=max(dl,L),R=min(dr,R);
    }
    if(L>1e9){
        cout<<n<<endl;
    }
    else cout<<L<<endl;
//    cerr<<L<<' '<<R<<endl;
}