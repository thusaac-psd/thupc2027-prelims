#include <bits/stdc++.h>

int main(){
    int n;
    std::cin>>n;
    int cnt=(n+1)/2;
    std::cout<<cnt<<std::endl;
    for(int i=1;i<=cnt;++i){
        std::cout<<i<<" "<<i+cnt-1<<std::endl;
    }
    std::string s;
    std::cin>>s;
    int cnt1=0;
    for(size_t i=0;i<s.size();++i){
        if(s[i]=='1')++cnt1;
    }
    if(s[0]=='1'){
        std::cout<<cnt1<<std::endl;
    }else{
        std::cout<<2*cnt-cnt1<<std::endl;
    }
    return 0;
}