#include <bits/stdc++.h>

using namespace std;

int f[100010], n;
int L[100010], R[100010], tot;

void ask1() {
    cout<<n-1<<'\n';
    for (int i=1; i<n; ++i)
        cout<<i<<' '<<i<<'\n';
    cout<<flush;
    int ans=n;
    string s; cin>>s;
    for (int i=1; i<n; ++i)
        if (s[i-1]=='1') ans=i;
    cout<<ans<<endl<<flush;
    exit(0);
}

void ask2() {
    cout<<n-2<<'\n';
    for (int i=1; i+1<n; ++i)
        cout<<i<<' '<<i+1<<'\n';
    cout<<flush;
    int ans=n;
    string s; cin>>s;
    for (int i=1; i+1<=n-2; ++i) {
        if (s[i-1]=='1' && s[i]!='1') {
            ans=i-1; 
        } else if (s[i-1]=='1' && s[i]=='1') {
            ans=i;
        } else if (s[i-1]=='0' && s[i]=='1') {
            ans=i+1;
        }
    }
    cout<<ans<<endl<<flush;
    exit(0);
}

int main() {
    ios::sync_with_stdio(false);
    cin>>n;

    if (n<=3) {
        ask1();
    } else if (n<=5) {
        ask2();
    }

    int l=2;
    L[++tot]=1; R[tot]=2;
    while (l+1<=n) {
        if (l+2>=n) {
            L[++tot]=l;
            R[tot]=l+1;
        }
        else {
            L[++tot]=l;
            R[tot]=l+2;
        }
        l+=2;
    }
    // int end=R[tot];
    // L[++tot]=1; R[tot]=1;
    // L[++tot]=end; R[tot]=end;
    cout<<tot<<'\n';
    for (int i=1; i<=tot; ++i) cout<<L[i]<<' '<<R[i]<<'\n';
    cout<<flush;
    // exit(0);
    string s; cin>>s;
    // for (int i=1; i<=tot; ++i) {
    //     if (L[i]==R[i] && s[i-1]=='1') {
    //         cout<<L[i]<<endl<<flush; exit(0);
    //     }
    // }
    if (s[0]=='1' && s[1]=='0') {
        cout<<"1"<<endl; exit(0);
    }
    for (int i=1; i+1<=tot; ++i) {
        if (s[i-1]=='1' && s[i]!='1') {
            cout<<L[i]+1<<endl<<flush; exit(0);
        } else if (s[i-1]=='1' && s[i]=='1') {
            cout<<R[i]<<endl<<flush; exit(0);
        }
        if (i+1==tot && s[i]=='1' && L[i+1]+1==R[i+1]) {
            cout<<R[i+1]<<endl<<flush; exit(0);
        }
    }
    cout<<n<<endl<<flush; exit(0);

}