#include<bits/stdc++.h>
using namespace std;
int t,tong[125];
string answer;
int main(){
    ios::sync_with_stdio(0);
    cin>>t;
    while(t--){
        string a,b;
        cin>>a>>b;
        for(char i='a';i<='z';i++)tong[i]=0;
        for(auto x:a)tong[x]^=1;
        for(auto x:b)tong[x]^=1;
        bool cc=1;
        for(char i='a';i<='z';i++){
            if(tong[i]){cc=0;break;}
        }
        answer.push_back('0'+cc);
    }
    cout<<answer;
    return 0;
}