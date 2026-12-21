#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
const int N=5000001;
int n;
char a[N];
int main()
{
    scanf("%d",&n);
    printf("%d\n",(n+1)/2);
    for(int i=1;i<=(n+1)/2;++i)
    {
        printf("%d %d\n",i,i+(n+1)/2-1);
    }
    fflush(stdout);
    scanf("%s",a+1);
    for(int i=1;i<=(n+1)/2-1;++i)
    {
        if(a[i]=='1'&&a[i+1]=='0')
        {
            printf("%d",i);
            return 0;
        }
        if(a[i]=='0'&&a[i+1]=='1')
        {
            printf("%d",i+(n+1)/2);
            return 0;
        }
    }
    if(a[1]=='1') printf("%d",(n+1)/2);
    else printf("%d",n);
    return 0;
}