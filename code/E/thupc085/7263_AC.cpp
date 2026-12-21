#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m-1;i++){
        cout<<i+1<<" "<<m+i<<endl;
    }
    cout<<m+1<<" "<<n<<endl;
    cout.flush();
    string a;
    cin>>a;
    int p;
    if(a.find('1')==string::npos){
        p=1;
    }else if(a[0]=='1'){
        int k=0;
        while(k<m&&a[k]=='1') ++k;
        p=k+1;
    }else{
        int s=0;
        while(s<m&&a[s]=='0'){
            ++s;
        }
        p=m+1+s;
    }
    cout<<p<<endl;
    cout.flush();
    return 0;
}
