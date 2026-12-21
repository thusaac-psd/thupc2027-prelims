#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;

int n,m,cnt;
string qry;
struct node{
    int l,r;
    bool q;
}a[200005];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);cout.tie(NULL);
    cin>>n;
    if(n%2) m=n/2+1;
    else m=n/2;
    cnt=n/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++){
        a[i].l=i+1;
        a[i].r=i+cnt;
        cout<<a[i].l<<' '<<a[i].r<<endl;
    }
    cin>>qry;
    int p1=-1,p2=-1;
    for(int i=0;i<m;i++)
        a[i+1].q=(qry[i]=='1');
    for(int i=1;i<=m;i++){
        if(a[i].q==1 && p1==-1) p1=i;
        if(a[i].q==1) p2=max(p2,i);
    }
    if(p1==-1){
        cout<<1<<endl;
        return 0;
    }
    if(n%2==0)
        cout<<p1+p2<<endl;
    else{
        if(p1+p2<=m) cout<<p1+p2<<endl;
        else cout<<p1+p2-1<<endl;
    }
    return 0;
}