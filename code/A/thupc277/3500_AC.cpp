#include<cstdio>
char c[1000005];
int num[26],a,b;
void Main(){
	scanf("%s",c+1),a=b=0;
	for(int i=0;i<26;i++)num[i]=0;
	for(int i=1;c[i];i++)num[c[i]-'a']++;
	for(int i=0;i<26;i++)if(num[i]&1)a^=1<<i;
	for(int i=0;i<26;i++)num[i]=0;
	scanf("%s",c+1);
	for(int i=1;c[i];i++)num[c[i]-'a']++;
	for(int i=0;i<26;i++)if(num[i]&1)b^=1<<i;
	putchar(a-b?'0':'1');
}
int main(){
	int t;
	scanf("%d",&t);
	while(t--)Main();
}