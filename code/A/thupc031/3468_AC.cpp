#include<bits/stdc++.h>
using namespace std;
void work(){
    vector<int> A(26),B(26);
    string a,b;
    cin>>a>>b;
    for(char c:a) A[c-'a']^=1;
    for(char c:b) B[c-'a']^=1;
    for(int i=0;i<26;i++){
        if(A[i]!=B[i]){
            cout<<0;
            return ;
        }
    }
    cout<<1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>t;
    while(t--) work();
    return 0;
}