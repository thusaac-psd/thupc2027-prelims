#include<bits/stdc++.h>
using namespace std;
int p;
int main(){
    int n; cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    if(n%2==0){
        for(int i=2,j=m+1;i<=m+1;i++,j++)
            cout<<i<<" "<<j<<endl;
        string s; cin>>s;
        int l=-1,r=-1;
        for(int i=0;i<m;i++){
            if(s[i]=='1'){
                if(l==-1) l=i;
                r=i;
            }
        }
        if(l==-1) p=1;
        else{
            if(!l) p=r+2;
            else p=m+1+l;
        }
    }
    else{
        for(int i=1,j=m;i<=m;i++,j++)
            cout<<i<<" "<<j<<endl;
        string s; cin>>s;
        int l=-1,r=-1;
        for(int i=0;i<m;i++){
            if(s[i]=='1'){
                if(l==-1) l=i;
                r=i;
            }
        }
        if(!l) p=r+1;
        else p=m+l;
    }
    cout<<p<<endl;
    return 0;
}