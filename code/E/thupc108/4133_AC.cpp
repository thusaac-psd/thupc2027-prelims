#include<bits/stdc++.h>
using namespace std;

int main(){
    int n;cin>>n;
    if(n&1){
        cout<<n/2+1<<endl;n--;
        cout<<"1 "<<n/2<<endl;
        for(int i=1;i<n/2;i++) cout<<i+1<<' '<<n-i<<endl;
        cout<<n+1<<" "<<n+1<<endl;
        string s;cin>>s;
        if(s.back()=='1') cout<<n+1<<endl;else{
            int z=n/2;
            for(int i=1;i<n/2;i++) if(s[i]=='0'){z=i;break;}
            if(s[0]=='0') z=n-z+1;
            cout<<z<<endl;
        }
    }
    else{
        cout<<n/2<<endl;
        cout<<"1 "<<n/2<<endl;
        for(int i=1;i<n/2;i++) cout<<i+1<<' '<<n-i<<endl;
        string s;cin>>s;
        int z=n/2;
        for(int i=1;i<n/2;i++) if(s[i]=='0'){z=i;break;}
        if(s[0]=='0') z=n-z+1;
        cout<<z<<endl;
    }
}