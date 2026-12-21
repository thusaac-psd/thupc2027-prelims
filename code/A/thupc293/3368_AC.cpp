#include<bits/stdc++.h>
using namespace std;
namespace Mortis{
void work(){
    string s,t;
    cin>>s>>t;
    array<int,26>buc{};
    for(const auto&c:s)++buc[c-'a'];
    for(const auto&c:t)++buc[c-'a'];
    bool flag=true;
    for(const auto&x:buc)if(x&1){flag=false;break;}
    cout<<flag;
}
void main(){
    int t;
    for(cin>>t;t--;work());
    cout<<'\n';
}
}
int main(){
    ios_base::sync_with_stdio(false),cin.tie(nullptr);
    Mortis::main();
    return 0;
}