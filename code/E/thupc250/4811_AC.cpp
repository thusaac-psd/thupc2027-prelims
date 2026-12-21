#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+1;
int n,m;
string res;
string program(){
    cin>>n;
    cout<<(m=(n+1)/2)<<endl;
    for(int i=1,j=(n+1)/2;i<=m;i++,j++)
        cout<<i<<' '<<j<<endl;
    cin>>res;
    if(*max_element(res.begin(),res.end())=='0'){
        cout<<n<<endl;
        return"H17";
    }
    if(*min_element(res.begin(),res.end())=='1'){
        cout<<(n+1)/2<<endl;
        return"H17";
    }
    res=' '+res;
    for(int i=1,j=(n+1)/2;i<m;i++,j++){
        if(res[i]!=res[i+1]){
            if(res[i]=='0')
                cout<<j+1<<endl;
            else
                cout<<i<<endl;
            break;
        }
    }
    return"H17";
}
string H17=program();
signed main(){
    return 0;
}