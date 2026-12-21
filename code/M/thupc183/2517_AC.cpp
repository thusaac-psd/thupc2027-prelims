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
int main(){
	puts("Mirror");
}