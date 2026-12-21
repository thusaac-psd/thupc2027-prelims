#include<bits/stdc++.h>
using namespace std;


using ll=long long;

void solve() {
    vector<ll>a(40);
    ll cnt=0;
    string s1;
    string s2;
    cin>>s1;
    cin>>s2;
    if (s1.size()%2!=s2.size()%2) {
        cout<<0;
        return;
    }

    sort(s1.begin(),s1.end());
    sort(s2.begin(),s2.end());

    for (int i=0;i<s1.size();i++) {
        a[s1[i]-'a']^=1;
    }
    for (int i=0;i<s2.size();i++) {
        a[s2[i]-'a']^=1;
    }
    for (int i=0;i<40;i++) {
        if (a[i]!=0) {
            cout<<0;
            return;
        }
    }
    cout<<1;

}
int main() {
    int t=1;
    cin>>t;
    while (t--) {
        solve();
    }
cout<<endl;
    return 0;

}#include<bits/stdc++.h>
using namespace std;


using ll=long long;

void solve() {
    vector<ll>a(40);
    ll cnt=0;
    string s1;
    string s2;
    cin>>s1;
    cin>>s2;
    if (s1.size()%2!=s2.size()%2) {
        cout<<0;
        return;
    }

    sort(s1.begin(),s1.end());
    sort(s2.begin(),s2.end());

    for (int i=0;i<s1.size();i++) {
        a[s1[i]-'a']^=1;
    }
    for (int i=0;i<s2.size();i++) {
        a[s2[i]-'a']^=1;
    }
    for (int i=0;i<40;i++) {
        if (a[i]!=0) {
            cout<<0;
            return;
        }
    }
    cout<<1;

}
int main() {
    int t=1;
    cin>>t;
    while (t--) {
        solve();
    }
cout<<endl;
    return 0;

}#include<bits/stdc++.h>
using namespace std;


using ll=long long;

void solve() {
    vector<ll>a(40);
    ll cnt=0;
    string s1;
    string s2;
    cin>>s1;
    cin>>s2;
    if (s1.size()%2!=s2.size()%2) {
        cout<<0;
        return;
    }

    sort(s1.begin(),s1.end());
    sort(s2.begin(),s2.end());

    for (int i=0;i<s1.size();i++) {
        a[s1[i]-'a']^=1;
    }
    for (int i=0;i<s2.size();i++) {
        a[s2[i]-'a']^=1;
    }
    for (int i=0;i<40;i++) {
        if (a[i]!=0) {
            cout<<0;
            return;
        }
    }
    cout<<1;

}
int main() {
    int t=1;
    cin>>t;
    while (t--) {
        solve();
    }
cout<<endl;
    return 0;

}