#include<bits/stdc++.h>

using namespace std;

int n,m;


int main(){
    cin.tie(0);
    cout.tie(0);
    cin>>n;
    m=ceil(1.0*n/2);
    int len=ceil(1.0*n/2);
    cout<<m<<'\n';
    if(n%2==0){
        for(int i=1;i<=m;i++){
            cout<<i+1<<' '<<i+len<<"\n";
        }
    }else{
        for(int i=1;i<=m;i++){
            cout<<i<<' '<<i+len-1<<"\n";
        }
    }
    fflush(stdout);
    string x;
    cin>>x;
    if(n%2==1){
        if(x[0]=='1'){
            int cou=0;
            for(int i=0;i<x.length();i++){
                if(x[i]=='1')cou++;
            }
            cout<<cou<<"\n";
        }else{
            int cou=x.length();
            for(int i=0;i<x.length();i++){
                if(x[i]=='0')cou++;
            }
            cout<<cou<<"\n";
        } 
    }else{
        int cou=0;
        for(int i=0;i<x.length();i++){
            if(x[i]=='1'){
                cou++;
            }
        }
        if(cou==0){
            cout<<1;
            return 0;
        }
        if(x[0]=='1'){
            cout<<cou+1;
            return 0;
        }
        cout<<1+x.length()+(x.length()-cou);
    }
    
    return 0;
}