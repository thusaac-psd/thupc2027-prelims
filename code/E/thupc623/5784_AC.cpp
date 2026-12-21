#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int d[N];
int main(){
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++)
        cout<<i<<' '<<i+m-1<<endl;
    for(int i=1;i<=m;i++){
        char c;
        cin>>c;
        if(c=='0') d[i]++,d[i+m]--;
        else d[1]++,d[i]--,d[i+m]++;
    }
    for(int i=1;i<=n;i++){
        d[i]+=d[i-1];
        if(!d[i]) cout<<i,exit(0);
    }
    return 0;
}