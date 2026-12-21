#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int T,n,m;
string s;
void solve(){
    cin>>n;
    if(n==1){
        cout<<0<<endl;
        cin>>s;
        cout<<1<<endl;
        return;
    }
    if(n==2){
        cout<<1<<endl;
        cout<<"1 1"<<endl;
        cin>>s;
        cout<<1+(s[0]=='0')<<endl;
        return;
    }
    if(n==3){
        cout<<2<<endl;
        cout<<"1 1"<<endl;
        cout<<"2 2"<<endl;
        cin>>s;
        if(s[0]=='1')cout<<1<<endl;
        else if(s[1]=='1')cout<<2<<endl;
        else cout<<3<<endl;
        return;
    }
    if(n%2==0){
        cout<<n/2<<endl;
        cout<<"1 2"<<endl;
        for(int i=2;i+2<n;i+=2)
            cout<<i<<' '<<i+2<<endl;
        cout<<n-2<<' '<<n-1<<endl;
        cin>>s;
        for(int i=0;i+1<(int)s.size();++i){
            if(s[i]=='1'&&s[i+1]=='0'){
                cout<<1+i*2<<endl;return;
            }else if(s[i]=='1'&&s[i+1]=='1'){
                cout<<2+i*2<<endl;return;
            }
        }if(s[(int)s.size()-1]=='1')cout<<n-1<<endl;
        else cout<<n<<endl;
        return;
    }else{
        cout<<(n+1)/2<<endl;
        cout<<"1 2"<<endl;
        for(int i=2;i+2<n;i+=2)
            cout<<i<<' '<<i+2<<endl;
        cout<<n-1<<' '<<n<<endl;
        cin>>s;
        for(int i=0;i+1<(int)s.size();++i){
            if(s[i]=='1'&&s[i+1]=='0'){
                cout<<1+i*2<<endl;return;
            }else if(s[i]=='1'&&s[i+1]=='1'){
                cout<<2+i*2<<endl;return;
            }
        }cout<<n<<endl;
    }
}signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    solve();
    return 0;
}