#include<bits/stdc++.h>
using namespace std;
int n,m,cnt;
string a;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>n;
    m=(n+1)/2;
    cout<<m<<"\n";
    for(int i=1;i<=m;i++){
        cout<<i<<" "<<i+m-1<<"\n";
    }
    cout.flush();
    cin>>a;
    for(int i=0;i<a.size();i++){
        if(a[i]=='1')cnt++;
    }
    if(a[0]=='1'){
        cout<<cnt<<endl;
    }else{
        cout<<2*m-cnt<<endl;
    }
    return 0;
}