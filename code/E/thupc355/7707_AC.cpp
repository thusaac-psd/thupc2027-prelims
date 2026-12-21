#include<bits/stdc++.h>
using namespace std;

void solve(){}

int main(){
    ios::sync_with_stdio(false);
	cin.tie(nullptr);
    int n,m;
    cin>>n;
    m = (1+n)/2;
    cout<<m<<'\n';
    for (int i = 1;i <= m;i++) {
        int l,r;
        if (m == 1) l = r = 1;
        else if (i == 1) {
            l = 1;
            r = 2;
        }
        else if (i == m) {
            l = 2*i - 2;
            r = l+1;
        }
        else {
            l = 2*i - 2;
            r = l + 2;
        }
        cout<<l<<' '<<r<<'\n';
    }
    cout.flush();
    string A;
    cin>>A;
    int s = 0,p;
    while (s<m&&A[s]=='0') {
        s++;
    }
    if (s==m) {
        p = 2*m;
    }
    else if (s==m-1) {
        p=2*m-1;
    } 
    else {
        p=2*s+1;
        if (A[s+1] == '1')p++;
    }
    cout<<p;
    return 0;
}