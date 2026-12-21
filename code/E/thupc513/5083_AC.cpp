#include<iostream>
#include<string>
#define endl '\n'
using namespace std;

int main(){
    int n;
    cin>>n;
    cout<<(n+1)/2<<endl;cout.flush();
    for(int i=2;i<=n-i+1;i++) cout<<i<<' '<<n-i+1<<endl;
    cout<<1<<' '<<n/2<<endl;
    cout.flush();
    string s;
    cin>>s;
    s=" 1"+s;
    int p=(n+1)/2;
    for(int i=1;i<(n+1)/2;i++) if(s[i]=='1'&&s[i+1]=='0'){p=i;break;}
    if(s[(n+1)/2+1]=='0') if(p<=n/2) p=n-p+1;
    cout<<p<<endl;
    cout.flush();
    return 0;
}