#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int n;
char s[N];
int main() {
    cin>>n;
    if(n&1) {
        int t=(n-1)/2;
        cout<<t+1<<endl;
        for(int i=1;i<=t+1;i++) cout<<i<<" "<<i+t<<endl;
        cout.flush();
        scanf("%s",s+1);
        if(s[1]=='1') {
            int cnt=0;
            for(int i=1;i<=t+1;i++) if(s[i]=='1') cnt++;
            cout<<cnt<<endl;
        }
        else {
            int cnt=0;
            for(int i=1;i<=t+1;i++) if(s[i]=='1') cnt++;
            cout<<n+1-cnt<<endl;
        }
        return 0;
    }
    else {
        int t=n/2;
        cout<<t<<endl;
        for(int i=1;i<=t;i++) cout<<i<<" "<<i+t<<endl;
        cout.flush();
        scanf("%s",s+1);
        if(s[1]=='1') {
            int cnt=0;
            for(int i=1;i<=t;i++) if(s[i]=='1') cnt++;
            cout<<cnt<<endl;
        }
        else {
            int cnt=0;
            for(int i=1;i<=t;i++) if(s[i]=='1') cnt++;
            cout<<n+1-cnt<<endl;
        }
        return 0;
    }
    return 0;
}