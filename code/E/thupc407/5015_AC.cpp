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
int b[N];
int main(){
	n=read();
	b[0]=1;
	if(n%2==0)n--;
	int len=(n+1)/2;
	for(int i=1;i+len-1<=n;i++){
		ql[++m]=i;qr[m]=i+len-1;
	}if(n%2==1)n++;
	printf("%d\n",m);
	for(int i=1;i<=m;i++)printf("%d %d\n",ql[i],qr[i]);
	fflush(stdout);
	scanf(" %s",res+1);
	for(int i=1;i<=m;i++){
		if(res[i]=='0')b[ql[i]]--,b[qr[i]+1]++;
		if(res[i]=='1'){
			b[0]--;b[ql[i]]++;
			b[qr[i]+1]--;b[n+1]++;
		}
	}
	for(int i=1;i<=n;i++){
		b[i]+=b[i-1];
		//cerr<<b[i]<<" ";
		if(b[i]>0){
			printf("%d",i);
			break;
		}
	}
	return 0;
}