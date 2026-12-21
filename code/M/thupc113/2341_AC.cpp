#include<bits/stdc++.h>
using namespace std;
#define debug(...) fprintf(stderr,__VA_ARGS__)
struct FSI{
	template<typename T>
	FSI& operator >> (T&res){
		res=0;T f=1;char ch=getchar();
		while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
		while(isdigit(ch)){res=(res*10)+(ch-48);ch=getchar();}
		res*=f;
		return *this;
	}
} scan;
int main(){
	cout<<"Mirror"<<endl;
	return 0;
}