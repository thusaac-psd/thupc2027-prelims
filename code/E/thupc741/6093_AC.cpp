//
// Created by weirh on 2026/12/13.
//
#include<bits/stdc++.h>
using namespace std;
int num1[30],num2[30];
int main() {
    int n;
    cin>>n;
    int m=n+1;
    m=m/2;
    if (n==2) {
        cout<<1<<'\n';
        cout<<2<<' '<<2<<'\n';
        cout.flush();
        string s;
        cin>>s;
        if (s=="1") cout<<2<<'\n';
        else cout<<1<<'\n';
        cout.flush();
        return 0;
    }
    cout<<m<<'\n';
    for (int i=1;i<=m;i++) {
        if (i==1) cout<<2<<' '<<3<<'\n';
        else if (i==m) cout<<2*i-1<<' '<<n<<'\n';
        else {
            cout<<2*i-1<<' '<<2*i+1<<'\n';
        }
    }
    cout.flush();
    string s;
    cin>>s;
    int idx=-114514;
    for (int i=0;i<s.size();i++) {
        if (s[i]=='1') {
            idx=i;
            break;
        }
    }
    if (idx==-114514) cout<<1<<'\n';
    else if (idx==m-1) cout<<n<<'\n';
    else if (s[idx+1]=='1') cout<<2*idx+3<<'\n';
    else cout<<2*idx+2<<'\n';
    cout.flush();
}
//2 3 1+2
//3 5 +2
//5 7 +2
//7 9
//(8-1)/2+1
//(9-1)/2