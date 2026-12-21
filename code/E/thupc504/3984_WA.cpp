#include<bits/stdc++.h>
using namespace std;
int n,m,ans,l[100011],r[100011];
char ch[100011];

int main(){
	scanf("%d",&n);
	m=(n+1)/2;
	printf("%d\n",m);
	for(int i=1;i<=m;i++){
		l[i]=i;
		r[i]=i+m-1;
		if(r[i]>n){
			l[i]=l[i]-(r[i]-n);
			r[i]=n;
		}
		printf("%d %d\n",l[i],r[i]);
	}
	fflush(stdout);
	scanf("%s",ch+1);
	ans=n;
	if(ch[1]=='1'){
		for(int i=1;i<=m;i++){
			if(ch[i]=='1'){
				ans=l[i];
			}
		}
	}else{
		for(int i=1;i<=m;i++){
			if(ch[i]=='1'){
				ans=l[i];
				break;
			}
		}
	}
	printf("%d\n",ans);
	fflush(stdout);
}