#include<iostream>
#include<algorithm>
#include<random>
#include<cstring>
#include<cmath>
#include<unordered_map>
#include<set>
#include<queue>
#include<assert.h>
#include<complex>
using namespace std;
namespace KitoTaisu{
	char *p1,*p2,buf[32769];
	#define nc() ((p1==p2&&(p2=(p1=buf)+fread(buf,1,32767,stdin),p1==p2))?EOF:*p1++)
	template<typename ra>
	ra read(){
		ra x=0,f=1;
		char ch=nc();
		while(ch<48||ch>57){
			if(ch=='-')f=-1;
			ch=nc();
		}
		while(47<ch&&ch<58){
			x=(x<<3)+(x<<1)+(ch^48);
			ch=nc();
		}
		return x*f;
	}
	template<typename ra>
	ra readmod(ra mod){
		ra x=0,f=1;
		char ch=nc();
		while(ch<48||ch>57){
			if(ch=='-')f=-1;
			ch=nc();
		}
		while(47<ch&&ch<58){
			x=(x<<3)+(x<<1)+(ch^48);
			x%=mod;
			ch=nc();
		}
		return x*f;
	}
	int readstr(char* str,char vl='a',char vr='z'){
		int len=0;
		char ch=nc();
		while(ch<vl||ch>vr){
			ch=nc();
		}
		while(vl<=ch&&ch<=vr){
			str[len++]=ch;
			ch=nc();
		}
		str[len]=0;
		return len;
	}
	char readchar(char vl='a',char vr='z'){
		char ch=nc();
		while(ch<vl||ch>vr){
			ch=nc();
		}
		return ch;
	}
}
using KitoTaisu::read;
using KitoTaisu::readmod;
using KitoTaisu::readstr;
using KitoTaisu::readchar;
int n,m,mark;
char str[100002];
int main(){
	cin>>n;
	m=(n+1)/2;
	printf("%d\n",m);
	if(n==2){
		printf("1 1\n"),fflush(stdout);
		cin>>str;
		if(str[0]=='1')printf("1\n"),fflush(stdout);
		else printf("0\n"),fflush(stdout);;
	}
	else{
		printf("1 2\n"),fflush(stdout);;
		for(int i=2;i<m;++i){
			printf("%d %d\n",(i-1)*2,i*2),fflush(stdout);
		}
		printf("%d %d\n",(m-1)*2,m*2-1),fflush(stdout);
		cin>>str;
		mark=n;
		for(int i=0;i<m;++i){
			if(str[i]=='1'){
				if(str[i+1]!='1')mark=i*2+1;
				else mark=(i+1)*2; 
				break;
			}
		}
		printf("%d\n",mark),fflush(stdout);
	}
	return 0;
}