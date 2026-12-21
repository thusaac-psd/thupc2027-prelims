#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin>>n;
    int k=(n+1)/2;
    cout<<k<<endl;
    for (int i=1;i<=k;i++){
        cout<<i<<" "<<i+k-1<<endl;
    }
    string a;
    cin>>a;
    int l=-1,r=-1;
    for(int i=0;i<k;i++){
        if(a[i]=='1'){
            if(l==-1){
                l=i;
            }
            r=i;
        }
    }
    int pos;
    if(l==-1){
        pos=n;
    }else if(l==0){
        pos=r+1;
    }else{
        pos=l+k;
    }
    cout<<pos<<endl;
    return 0;
}