#include<bits/stdc++.h>
#define ci const int
#define ll long long
using namespace std;
int read(){
	char ch=getchar();int res=0,fl=1;
	while(ch<'0'||ch>'9')fl=ch=='-'?-1:1,ch=getchar();
	while(ch>='0'&&ch<='9')res=(res<<1)+(res<<3)+(ch^48),ch=getchar();
	return res*fl;
}
void out(ci x){
	if(x<0)putchar('-'),out(-x);
	else{
		if(x>9)out(x/10);
		putchar(x%10+48);
	}
}
int st[26];
int main(){
	int T=read();
	while(T--){
		int c,tag=0;
		for(int i=0;i<26;i++)
			st[i]=0;
		while((c=getchar())<'a'||c>'z');
		st[c-'a']=1;
		do{
			c=getchar();
			if(c=='\n'||c==EOF)
				tag++;
			else if(c>='a'&&c<='z')
				st[c-'a']^=1;
		}while(tag<2);
		for(int i=0;i<25;i++)
			st[i+1]+=st[i];
		if(st[25]==0)putchar(49);
		else putchar(48);
	}
	putchar(10);
}