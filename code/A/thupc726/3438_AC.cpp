#include<bits/stdc++.h>
using namespace std;
int T,num[105],fl;
string A,B;
int main()
{
    cin>>T;
    while(T--)
    {
        cin>>A>>B;
        for(int i=0;i<26;i++) num[i]=0;
        fl=1;
        for(char ch:A) num[ch-'a']++;
        for(char ch:B) num[ch-'a']++;
        for(int i=0;i<26;i++) if(num[i]&1) fl=0;
        cout<<fl;
    }
    return 0;
}