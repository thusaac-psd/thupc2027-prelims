#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin>>n;
    int m=0;
    if(n%2==1)cout<<(n+1)/2;
    else cout<<n/2;
    if(n%2==1)m=-(n+1)/2;
    else m=n/2;
    for(int l=1;l<=m;l++){
        int r=2*m-l;
        if(r>n)r=n;
        cout<<l+1<<' '<<r;
    }
     cout.flush();
     string a;
     cin>>a;
     string c="0";
     c+=a;
     a=c;
     int num=0;
     while(num<m&&a[num+1]=='1')num++;
     if(a[num+1]=='0'||num==m){
        cout<<num+1;
        cout.flush();
        return 0;
     }
     num=0;
     while(a[m-num]=='0')num++;
     cout<<m+num+1;
     cout.flush();
    return 0;
}
