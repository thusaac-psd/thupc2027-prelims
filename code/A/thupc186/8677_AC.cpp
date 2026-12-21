#include<bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin>>t;
    while(t--) {
        string a,b;
        cin>>a>>b;
        int n=a.length();
        int m=b.length();
        int sum1[27]={0};
        int sum2[27]={0};
        for(int i=0;i<n;i++) {
            sum1[a[i]-'a']++;
            sum1[a[i]-'a']=sum1[a[i]-'a']%2;
        }
        for(int i=0;i<m;i++) {
            sum2[b[i]-'a']++;
            sum2[b[i]-'a']=sum2[b[i]-'a']%2;
        }
        bool flag=true;
        for(int i=0;i<27;i++) {
            if(sum1[i]!=sum2[i]) {
                flag=false;
            }
        }
        if(flag==true) {
            cout<<"1";
        }else {
            cout<<"0";
        }
    }
    return 0;
}