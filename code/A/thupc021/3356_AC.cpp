#include <iostream>
using namespace std;
int t,cnt[26];
string a,b;
int main() {
    // Your code here
    cin>>t;
    while(t--)
    {
        for(int i=0;i<26;i++)
            cnt[i]=0;
        cin>>a>>b;
        for(char c:a)
            cnt[c-'a']++;
        for(char c:b)
            cnt[c-'a']--;
        bool f=0;
        for(int i=0;i<26;i++)
            f|=cnt[i]&1;
        cout<<!f;
    }
    return 0;
}