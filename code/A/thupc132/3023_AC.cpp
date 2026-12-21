#include<bits/stdc++.h>
using namespace std;
int T;
string s1,s2;
bool cn[1145];
int main()
{
    //freopen("1.in","r",stdin);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>T;
    while(T--)
    {
        cin>>s1>>s2;
        for(char i='a';i<='z';i++)
            cn[i]=0;
        for(int i=0;i<s1.length();i++)
            cn[s1[i]]^=1;
        for(int i=0;i<s2.length();i++)
            cn[s2[i]]^=1;
        bool flag=1;
        for(char i='a';i<='z';i++)
            if(cn[i])
                flag=0;
        cout<<flag;
    }
    return 0;
}
