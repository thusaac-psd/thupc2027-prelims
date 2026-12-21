#include <bits/stdc++.h>
using namespace std;
int t1[27],t2[27];
string a,b;
int n;
int main() {
    cin>>n;
    for (int i=1;i<=n;i++) 
    {
        cin>>a>>b;
        bool f=1;
        for (int j=0;j<=25;j++) t1[j]=t2[j]=0;
        for (int j=0;j<a.length();j++) t1[a[j]-'a'+1]++;
        for (int j=0;j<b.length();j++) t2[b[j]-'a'+1]++;
        for (int j=0;j<=25&&f;j++)
        {
            if (abs(t1[j]-t2[j])%2!=0) f=0;
        }
        cout<<f;
    }
    return 0;
}
