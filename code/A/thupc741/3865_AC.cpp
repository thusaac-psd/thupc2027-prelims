//
// Created by weirh on 2026/12/13.
//
#include<bits/stdc++.h>
using namespace std;
int num1[30],num2[30];
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin>>t;
    while (t--) {
        string a,b;
        cin>>a>>b;
        for (int i=0;i<a.length();i++) {
            num1[a[i]-'a'+1]++;
        }
        for (int i=0;i<b.length();i++) {
            num2[b[i]-'a'+1]++;
        }
        int flag=1;
        for (int i=1;i<=26;i++) {
            if (num1[i]%2!=num2[i]%2) {
                flag=0;
                break;
            }
        }
        if (flag) cout<<1;
        else cout<<0;
        for (int i=0;i<=29;i++) {
            num1[i]=0;
            num2[i]=0;
        }
    }
}