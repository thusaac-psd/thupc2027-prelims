#include <bits/stdc++.h>
int N,oo;char s[10000009];
signed main(void) {
	scanf("%d",&N);
    if(N%2==0) {
    	printf("%d\n",N/2);
    	printf("%d %d\n",1,N/2);
    	for(int i=2;i<=N/2;i++) {
    		printf("%d %d\n",i,N-i+1);
    	}
    	fflush(stdout);
    	scanf("%s",s+1);
    	oo=1;
    	for(int i=2;i<=N/2;i++) {
    		if(s[i]=='1') {
    			oo=i;
    		}
    	}
    	if(s[1]=='0') oo=N-oo+1;
   	} else {
	    printf("%d\n",N/2+1);
    	printf("%d %d\n",1,N/2);
    	for(int i=2;i<=N/2+1;i++) {
    		printf("%d %d\n",i,N-i+1);
    	}
    	fflush(stdout);
    	scanf("%s",s+1);
    	oo=1;
    	for(int i=2;i<=N/2+1;i++) {
    		if(s[i]=='1') {
    			oo=i;
    		}
    	}
    	if(s[1]=='0') oo=N-oo+1;
    }
    printf("%d",oo);return 0;
}