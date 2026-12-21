#include<bits/stdc++.h>
using namespace std;
char s[1000001];
long long T,a,an[1000001],v[100001],b;
int main()
{
    scanf("%lld",&a);
    b=(a+1)/2;
    printf("%lld\n",b);
    for(int i=1;i<=b;i++)
    {
        printf("%d %lld\n",i,i+b-1);
    }
    fflush(stdout);
    scanf("%s",s+1);
    if(s[1]=='0')
    {
        int lst=b+1;
        for(int i=1;i<=b;i++)
        {
            if(s[i]=='1')
            {
                lst=i;break;
            }
        }
        printf("%d",b+lst-1);
    }
    else
    {
        int lst=b+1;
        for(int i=1;i<=b;i++)
        {
            if(s[i]=='0')
            {
                lst=i;break;
            }
        }
        printf("%d",lst-1);
    }
    fflush(stdout);
    return 0;
}