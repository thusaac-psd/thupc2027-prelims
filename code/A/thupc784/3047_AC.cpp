//队内板子使用的模板代码来自 北京大学-摆烂人 下载链接找不到了。可能会有板子内容相同的情况。
#include<bits/stdc++.h>
using namespace std;
int cnt[30];
char a[1000006];
int T;
int main()
{
    cin>>T;
    while(T--)
    {
        for(int i=0;i<26;i++)   cnt[i]=0;
        cin>>a;
        for(int i=0;a[i];i++)   cnt[a[i]-'a']^=1;
        cin>>a;
        for(int i=0;a[i];i++)   cnt[a[i]-'a']^=1;
        bool b=0;
        for(int i=0;i<26;i++)   b|=cnt[i];
        cout<<!b;
    }
    return 0;
}