#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m;
int a[N];
int main(){
    cin>>n;
    m=(n+1)/2;
    cout<<m;
    cout.flush();
    cout<<endl;
    cout.flush();
    for(int i=1;i<=m;i++){
        cout<<i;
        cout.flush();
        cout<<' ';
        cout.flush();
        cout<<i+m-1;
        cout.flush();
        cout<<endl;
        cout.flush();
    }
    for(int i=1;i<=m;i++) cin>>a[i];
    if(a[1]==0){
        for(int i=2;i<=m;i++){
            if(a[i]==1){
                cout<<i+m-1;
                cout.flush();
                return 0;
            }
        }
        cout<<n;
        cout.flush();
    }else{
        for(int i=2;i<=m;i++){
            if(a[i]==0){
                cout<<i-1;
                cout.flush();
                return 0;
            }
        }
        cout<<m;
        cout.flush();
    }
    return 0;
}