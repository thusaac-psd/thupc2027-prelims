#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin>>n;
    int m=0,t=1;
    while(t<n){
        t<<=1;
        m++;
    }
    cout<<m<<"\n";
    for(int i=0;i<m;i++){
        int l=n+1,r=0;
        for(int j=1;j<=n;j++){
            if(((j-1)>>i)&1){
                if(l>r) l=r=j;
                else r=j;
            }
        }
        cout<<l<<" "<<r<<"\n";
    }
    cout.flush();
    string s;
    cin>>s;
    int w=0;
    for (int i=0;i<m;i++){
        if(s[i]=='1') w|=(1<<i);
    }
    cout<<w+1<<"\n";
    return 0;
}