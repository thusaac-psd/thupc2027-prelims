#include<stdio.h>
const int N=1e6+5;
char s1[N], s2[N];
int c1[30], c2[30];
int main(int argc, char** argv) {
	int T;
	scanf("%d", &T);
	while(T--) {
		for(int i=0; i<26; i++)
			c1[i]=c2[i]=0;
		scanf("%s %s", s1, s2);
		for(int i=0; s1[i]; i++)
			c1[s1[i]-'a']++;
		for(int i=0; s2[i]; i++)
			c2[s2[i]-'a']++;
		bool flag=true;
		for(int i=0; flag && i<26; i++)
			if((c1[i]-c2[i])&1) flag=false;
		if(flag)
			printf("1");
		else printf("0");
	}
	return 0;
}