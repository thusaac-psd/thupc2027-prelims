#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    int m=(n+1)/2;
    int mid=(n+1)/2;
    cout<<m<<'\n';
    cout<<1<<' '<<mid<<endl;
    for (int i=m-1;i>=1;i--){
        if (n&1) cout<<mid-i+1<<' '<<mid+i-1<<endl;
        else cout<<mid-i+1<<' '<<mid+i<<endl;
    }
    string s;
    cin>>s;
    int ed=s.size();
    for (int i=1;i<m;i++) {
        if (s[i]=='0') {
            ed=i;
            break;
        }
    }
    if (s[0]=='1') cout<<ed;
    else cout<<n-ed+1;
    return 0;
}