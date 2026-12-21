#include<bits/stdc++.h>
using namespace std;

int a[30],b[30];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin >> T;
    while(T--){
        string s1,s2;
        cin >> s1 >> s2;
        for(int i=1;i<=26;i++)a[i]=b[i]=0;
        for(int i=0;i<s1.length();i++){
            a[s1[i]-'a'+1]++;
            a[s1[i]-'a'+1]%=2;
        }
        for(int i=0;i<s2.length();i++){
            b[s2[i]-'a'+1]++;
            b[s2[i]-'a'+1]%=2;
        }
        bool flag=1;
        for(int i=1;i<=26;i++){
            if(a[i]!=b[i])flag=0;
        }
        cout << flag;
    }
    return 0;
}