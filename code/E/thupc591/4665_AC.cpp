#include<bits/stdc++.h>
using namespace std;
string s;
int n,m;
int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n;
    if(n==1){
        cout<<"0\n";
        cout.flush();
        cin>>s;
        cout<<"1";
        return 0;
    }
    if(n==2){
        cout<<"1\n1 1\n";
        cout.flush();
        cin>>s;
        if(s[0]=='1')cout<<"1";
        else cout<<"2";
        return 0;
    }
    if(n==3){
        cout<<"2\n1 1\n3 3\n";
        cout.flush();
        cin>>s;
        if(s[0]=='1')cout<<"1";
        else if(s[1]=='1')cout<<"3";
        else cout<<"2";
        return 0;
    }
    if(n&1){
        m=n+1>>1;
        cout<<m<<"\n1 2\n";
        for(int i=4;i<n;i+=2){
            cout<<i-2<<' '<<i<<'\n';
        }
        cout<<n-1<<' '<<n<<'\n';
        cout.flush();
        cin>>s;
        if(s[0]=='1'&&s[1]=='0')cout<<1;
        else if(s[0]=='1'&&s[1]=='1')cout<<2;
        else if(s[m-1]=='1'&&s[m-2]=='0')cout<<n;
        else{
            for(int i=1;i<m-1;i++){
                if(s[i]=='1'){
                    if(s[i+1]=='0')cout<<(i<<1)+1;
                    else cout<<(i+1<<1);
                    return 0;
                }
            }
        }
    }else{
        m=n>>1;
        cout<<m<<"\n1 2\n";
        for(int i=4;i<n;i+=2){
            cout<<i-2<<' '<<i<<'\n';
        }
        cout<<n-2<<' '<<n-1<<'\n';
        cout.flush();
        cin>>s;
        if(s[0]=='1'&&s[1]=='0')cout<<1;
        else if(s[0]=='1'&&s[1]=='1')cout<<2;
        else{
            for(int i=1;i<m-1;i++){
                if(s[i]=='1'){
                    if(s[i+1]=='0')cout<<(i<<1)+1;
                    else cout<<(i+1<<1);
                    return 0;
                }
            }
            if(s[m-1]=='1')cout<<n-1;
            else cout<<n;
        }
    }
    return 0;
}