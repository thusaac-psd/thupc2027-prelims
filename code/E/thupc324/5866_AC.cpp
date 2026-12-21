#include <bits/stdc++.h>
using namespace std;
int n;
int main(){
    cin>>n;
    cout<<(n+1)/2<<endl;
    cout.flush();
    if(n==2){
        cout<<1<<" "<<1<<endl;
        cout.flush();
    }else{
        if(n%2==0) n=n-1;
        cout<<1<<" "<<(n+1)/2<<endl;
        cout.flush();
        for(int i=2;i<=(n+1)/2-1;i++){
            cout<<i<<" "<<i+(n+1)/2-1<<endl;
            cout.flush();
        }
        cout<<(n+1)/2<<" "<<n<<endl;
        cout.flush();
    }
    string s;
    cin>>s;
    if(n==2){
        if(s[0]=='0') cout<<2<<endl;
        if(s[0]=='1') cout<<1<<endl;
        cout.flush();
    }else{
        for(int i=1;i<=s.size()-1;i++){
            if(s[i]==s[i-1]) continue;
            else{
                if(s[i]=='0'){
                    cout<<i<<endl;
                    cout.flush();
                    return 0;
                }
                if(s[i]=='1'){
                    cout<<(i+1)+(n+1)/2-1<<endl;
                    cout.flush();
                    return 0;
                }
            }
        }
        if(s[0]=='0') cout<<n+1<<endl;
        if(s[0]=='1') cout<<(n+1)/2<<endl;
        cout.flush();
    }
    return 0;
}