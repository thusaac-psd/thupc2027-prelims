#include<set>
#include<map>
#include<list>
#include<queue>
#include<stack>
#include<string>
#include<math.h>
#include<time.h>
#include<vector>
#include<bitset>
#include<memory>
#include<utility>
#include<fstream>
#include<stdio.h>
#include<sstream>
#include<iostream>
#include<stdlib.h>
#include<string.h>
#include<algorithm>
using namespace std;
char ans[1000005];
int main()
{
    #ifdef absi2011
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    #endif
    int n;
    scanf("%d",&n);
    int m = n/2;
    printf("%d\n",m);
    fflush(stdout);
    int i;
    for (i=0;i<m;i++)
    {
        printf("%d %d\n", i+1, i+m+1);
    }
    fflush(stdout);
    scanf("%s",ans);
    int status;
    int answer = n/2+1;
    if (ans[0] == '1')
    {
        status = 0;
    }
    else
    {
        status = 1;
    }
    ans[m] = '1';
    for (i=0;i<=m;i++)
    {
        if (ans[i] == '1')
        {
            if (status == 1)
            {
                answer = i + 1 + m;
                break;
            }
        }
        if (ans[i] == '0')
        {
            if (status == 0)
            {
                answer = i;
                break;
            }
        }
    }
    printf("%d\n",answer);
    return 0;
} 
