#include<stdio.h>
#include<string.h>

char str1[1000010],str2[1000010];

int main()
{
    int t;
    scanf("%d",&t);
    for(int i=0;i<=t-1;i++)
    {
        scanf("%s",str1);
        scanf("%s",str2);
        int len1=strlen(str1);
        int len2=strlen(str2);
        int ch1[26]={0},ch2[26]={0};
        for(int i=0;i<=len1-1;i++)
        {
            int temp=str1[i]-'a';
            ch1[temp]++;
            ch1[temp]=ch1[temp]%2;
        }
        for(int i=0;i<=len2-1;i++)
        {
            int temp=str2[i]-'a';
            ch2[temp]++;
            ch2[temp]=ch2[temp]%2;
        }
        int flag=1;
        for(int i=0;i<=25;i++)
        {
            if(ch1[i]!=ch2[i])
            flag=0;
        }
        printf("%d",flag);
    }
    return 0;
}