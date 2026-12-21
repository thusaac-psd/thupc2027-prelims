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
int cnt[255];
int main()
{
    #ifdef absi2011
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    #endif
    ios::sync_with_stdio(false);
    string a,b;
    int t;
    cin >> t;
    int zu;
    for (zu=0;zu<t;zu++)
    {
        cin >> a >> b;
        memset(cnt, 0, sizeof(cnt));
        int i;
        for (i=0;i<(int)a.length();i++)
        {
            cnt[a[i]] ++;
        }
        for (i=0;i<(int)b.length();i++)
        {
            cnt[b[i]] ++;
        }
        for (i=0;i<200;i++)
        {
            if (cnt[i] % 2 == 1)
            {
                break;
            }
        }
        if (i == 200)
        {
            printf("1");
        }
        else
        {
            printf("0");
        }
    }
    return 0;
} 
