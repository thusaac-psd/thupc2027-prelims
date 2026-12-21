#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define endl '\n'
template<typename T>
void debug(const char* n,T v){
    const char* e=n;
    while(*e&&*e!=',')++e;
    cout<<string(n,e-n)<<'='<<v<<endl;
}
template<typename T,typename... A>
void debug(const char* n,T v,A... r){
    const char* e=n;
    while(*e&&*e!=',')++e;
    cout<<string(n,e-n)<<'='<<v<<',';
    while(*e&&(*e==','||*e==' '))++e;
    debug(e,r...);
}
#define dbg(...) debug(#__VA_ARGS__,__VA_ARGS__)
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout<<"Mirror\n";
    return 0;
}