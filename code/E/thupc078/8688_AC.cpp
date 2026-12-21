#include <iostream>
using namespace std;
int main() {
    int n;cin>>n;
    cout<<(n+1)/2<<'\n';
    for(int i=1;i<=(n+1)/2;i++) cout<<i+1<<' '<<min(i+(n+1)/2,n)<<'\n';
    int l=n+1,r=0;
    string a;
	cin>>a,a=' '+a;
    for(int i=1;i<=(n+1)/2;i++){
        if(a[i]=='1') l=min(l,i),r=max(r,i);
    }
    if(!r) cout<<1;
    else if(r==(n+1)/2) cout<<l+(n+1)/2;
    else cout<<r+1;
    return 0;
}
