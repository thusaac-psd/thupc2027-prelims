#include<iostream>
#include<string>
#include<vector>
std::string ans;
void solve(){
    std::string a,b;
    std::cin>>a>>b;
    std::vector<int>cnt1(26,0),cnt2(26,0);
    for(int i=0;i<26;i++)cnt1[i]=cnt2[i]=0;
    for(char c:a){
        cnt1[c-'a']=(cnt1[c-'a']+1)%2;
    }
    for(char c:b){
        cnt2[c-'a']=(cnt2[c-'a']+1)%2;
    }
    for(int i=0;i<26;i++){
        if(cnt1[i]!=cnt2[i]){
            ans.push_back('0');
            return;
        }
    }
    ans.push_back('1');
}
int main(){
    int T;
    std::cin>>T;
    while(T--)solve();
    std::cout<<ans;
    return 0;
}
/*10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a
*/