#include<string>
#include<iostream>
#include<algorithm>
using namespace std;

const int N=1e5+5;

int n,m;
int o,l,r;
string s;

struct node{
    int s,e;
}q[N];

int main(){
    cin>>n;
    m=(n+1)>>1;
    int mid=n/2;
    for(int i=1;i<=m;i++){
        if(i%2!=0){
            q[i].s=1+o;
            q[i].e=mid+o;
            o++;
        }
        else{
            q[i].s=mid-o+1;
            q[i].e=n-o;
        }
    }
    cout<<m<<endl;
    for(int i=1;i<=m;i++){
        cout<<q[i].s<<" "<<q[i].e<<endl;
    }
    cin>>s;
    s=' '+s;l=1;r=n;
    for(int i=1;i<=m;i++){
        if(s[i]=='1'){
            l=max(l,q[i].s);
            r=min(r,q[i].e);
        }
        else{
            if(q[i].s>l) r=min(r,q[i].s-1);
            if(q[i].e<r) l=max(l,q[i].e+1);
        }
    }
    cout<<l<<endl;

    return 0;
}



