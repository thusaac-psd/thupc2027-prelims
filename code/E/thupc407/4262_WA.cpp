#include<bits/stdc++.h>
#define N 100010
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')f=-1;ch=getchar();}
	while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int n,ql[N],qr[N],m=0;
char res[N];
bool b[N];
int main(){
	n=read();
	for(int i=1;i<=n;i++)b[i]=1;
	for(int i=1;i<=n-1;i+=3){
		if(n-i>=3){
			ql[++m]=i,qr[m]=i+1;
			ql[++m]=i+1,qr[m]=i+2;
		}else if(n-i==2){
			ql[++m]=i,qr[m]=i;
			ql[++m]=i+1,qr[m]=i+1;
		}else{
			ql[++m]=i,qr[m]=i;
		}
	}
	printf("%d\n",m);
	for(int i=1;i<=m;i++)printf("%d %d\n",ql[i],qr[i]);
	fflush(stdout);
	scanf(" %s",res+1);
	for(int i=1;i<=m;i++){
		for(int j=ql[i];j<=qr[i];j++)b[j]&=(res[i]-'0');
	}
	for(int i=1;i<=n;i++){
		if(b[i]){
			printf("%d",i);
			break;
		}
	}
	return 0;
}