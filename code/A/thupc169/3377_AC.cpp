#include<bits/stdc++.h>
using namespace std;
char s[1000001];
long long T,a,an[1000001],v[100001];
int main()
{
    scanf("%lld",&T);
    for(int ii=1;ii<=T;ii++)
    {
        scanf("%s",s+1);
        a=strlen(s+1);
        for(int i=0;i<26;i++) v[i]=0;
        for(int i=1;i<=a;i++)
        {
            v[s[i]-'a']^=1;
        }
        scanf("%s",s+1);
        a=strlen(s+1);
        for(int i=1;i<=a;i++)
        {
            v[s[i]-'a']^=1;
        }
        bool fl=1;
        for(int i=0;i<26;i++)
        {
            if(v[i]) fl=0;
        }
        if(fl) an[ii]=1;
        else an[ii]=0;
    }
    for(int i=1;i<=T;i++) printf("%lld",an[i]);
    return 0;
}