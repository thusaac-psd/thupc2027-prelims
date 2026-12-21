#include <bits/stdc++.h>

using namespace std;

int n;
string s;

int main(){
    cin>>n;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;++i){
        cout<<max(1,2*i-2)<<" "<<min(2*i,n-1)<<endl;
    }
    cin>>s;
    int pl1=-1,pl2=-1;
    for(int i=0;i<(n+1)/2;++i){
        if(s[i]=='1'){
            if(pl1==-1)
                pl1=i+1;
            else
                pl2=i+1;
        }
    }
    if(pl1==-1)
        cout<<n<<endl;
    else if(pl2==-1){
        cout<<2*pl1-1<<endl;
    }
    else{
        cout<<2*pl1<<endl;
    }
    return 0;
}