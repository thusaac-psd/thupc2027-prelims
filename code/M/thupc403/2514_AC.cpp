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
int main(){
	printf("Mirror");
	return 0;
}