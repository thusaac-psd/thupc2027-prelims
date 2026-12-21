#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>t;
    while(t--){
        string a,b;
        cin>>a>>b;
        int s=0;
        for(char c:a)s^=1<<(c-'a');
        for(char c:b)s^=1<<(c-'a');
        cout<<(s==0);
    }
    cout<<'\n';
    return 0;
}