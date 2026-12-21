#include<iostream>
using namespace std;
long long T;
string s1,s2;
long long cnt1[30],cnt2[30];
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>T;
    while (T--){
        for (long long i=0;i<26;i++) {
            cnt1[i]=cnt2[i]=0;
        }
        cin>>s1>>s2;
        for (long long i=0;i<s1.size();i++) {
            cnt1[s1[i]-'a']++;
            cnt1[s1[i]-'a']%=2;
        }
        for (long long i=0;i<s2.size();i++) {
            cnt2[s2[i]-'a']++;
            cnt2[s2[i]-'a']%=2;
        }
        long long flag=1;
        for (long long i=0;i<26;i++) {
            if (cnt1[i]!=cnt2[i]) {
                flag=0;
            }
        }
        if (flag) cout<<1;
        else cout<<0;
    }
    return 0;
}