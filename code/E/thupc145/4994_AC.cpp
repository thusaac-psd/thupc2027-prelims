#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<"\n";
    for(int i=0;i<m;i++){
        int l=i+2;
        int r=min(i+1+m,n);
        cout<<l<<" "<<r<<"\n";
    }
    cout.flush();
    string s;
    cin>>s;
    int first=-1,last=-1;
    for(int i=0;i<m;i++){
        if(s[i]=='1'){
            if(first==-1) first=i;
            last=i;
        }
    }
    int p;
    if(first==-1){
        p=1;
    }
	else if(first==0){
        p=last+2;
    }
	else{
        p=m+first+1;
    }
    cout<<p<<"\n";
    return 0;
}