#include<bits/stdc++.h>
using namespace std;
int a,b;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int t;
    cin>>t;
    while(t--){
        a=b=0;
        string s;
        cin>>s;
        for(char c:s)a^=1<<(c-'a');
        cin>>s;
        for(char c:s)b^=1<<(c-'a');
        printf("%d",a==b);
    }
}