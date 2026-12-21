#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;++i)
using namespace std;
const int N=1e6+100;
int T,ch[30],ch2[30];
char s[N],t[N]; 
void mian()
{
	scanf("%s%s",s+1,t+1);
	int slen=strlen(s+1),tlen=strlen(t+1);
	rep(i,1,26)ch[i]=ch2[i]=0;
	rep(i,1,slen)ch[s[i]-'a'+1]^=1;
	rep(i,1,tlen)ch2[t[i]-'a'+1]^=1;
	rep(i,1,26)if(ch[i]!=ch2[i]){printf("0");return;}
	printf("1");
}
int main(){
	scanf("%d",&T);
	while(T--)mian();


	return 0;
}
