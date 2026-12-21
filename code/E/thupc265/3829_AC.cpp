#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<48||ch>57){
		if(ch=='-')f=-f;
		ch=getchar();
	}
	while(ch>=48&&ch<=57){
		x=x*10+ch-48;
		ch=getchar();
	}
	return x*f;
}
char cread(){
	char ch=getchar();
	while(ch<48||ch>57){
		ch=getchar();
	}
	return ch-48;
}
int s[100001];
int main(){
	int a,b(0);
	a=read();
	cout<<(a+1>>1)<<'\n';
	cout<<1<<' '<<(a>>1)<<'\n';
	for(int v=2;v<=(a+1>>1);++v){
		cout<<v<<' '<<a-v+1<<'\n';
	}
	cout.flush(); 
	for(int v=1;v<=(a+1>>1);++v){
		s[v]=cread();
		b=b+s[v];
	}
	if(s[1]){
		b=1;
		for(int v=2;v<=(a+1>>1);++v){
			if(s[v])++b;
		}
	}
	else{
		b=a;
		for(int v=2;v<=(a+1>>1);++v){
			if(s[v])--b;
		}
	}
	cout<<b;
	cout.flush(); 
	return 0;
} 