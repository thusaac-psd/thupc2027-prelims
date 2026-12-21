#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,m,len;
int L[N],R[N],a[N];
string s;

int main(){
    cin>>n;
    m=(n+1)/2; len=(n+1)/2;
    for(int i=1;i<=m;i++) L[i]=i,R[i]=i+len-1;
    cout<<m<<endl;
    for(int i=1;i<=m;i++) cout<<L[i]<<" "<<R[i]<<endl;
    cin>>s;
    for(int i=1;i<=m;i++) a[i]=(s[i-1]-'0');
    if(n%2==0){
        if(a[1]){
            int lst=1;
            for(int i=1;i<=m;i++){
                if(!a[i]) break;
                lst=i;
            }
            cout<<lst<<endl;
        }
        else {
            int lst=m+1;
            for(int i=m;i;i--){
                if(!a[i]) break;
                lst=i;
            }
            lst=m-lst+1;
            cout<<n-lst<<endl;
        }
    }
    else {
        if(a[1]){
            int lst=1;
            for(int i=1;i<=m;i++){
                if(!a[i]) break;
                lst=i;
            }
            cout<<lst<<endl;
        }
        else {
            int lst=m+1;
            for(int i=m;i;i--){
                if(!a[i]) break;
                lst=i;
            }
            lst=m-lst+1;
            cout<<n-lst+1<<endl;
        }
    }
    return 0;
}