#include<iostream>
#include<string>
#define endl '\n'
using namespace std;

int main(){
    int n;
    cin>>n;
    cout<<n-1<<endl;cout.flush();
    for(int i=1;i<n;i++) cout<<i<<' '<<i<<endl;
    cout.flush();
    string s;
    cin>>s;
    s+='1';
    for(int i=0;i<n;i++) if(s[i]=='1'){cout<<i+1<<endl;break;}
    cout.flush();
    return 0;
}