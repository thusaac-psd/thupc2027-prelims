#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
void write(int x){
	if(x<0){
		x=-x;
		putchar('-');
	}
	if(x>9){
		write(x/10);
	}
	putchar(x%10+'0');
}
struct node{
	int l,r;
};
node q[200010];
int idx=1;
signed main(){
	int n=read();
	if(n==2){
		puts("1");
		puts("1 1");
		cout.flush();
		int op=read();
		if(op==1) puts("1");
		else puts("2");
		cout.flush();
		return 0;
	}
	q[1]={1,n/2};
	int l=n/2,r=n/2+1;
	for(;l>1||r<n;l--,r++){
		q[++idx]={l,r};
	}
	cout<<idx<<'\n';
	for(int i=1;i<=idx;i++){
		cout<<q[i].l<<' '<<q[i].r<<'\n';
	}
	cout.flush();
	string s;
	cin>>s;
	if(s[0]=='1'){
		for(int i=1;i<s.size();i++){
			if(s[i]=='1'){
				cout<<q[i+1].l<<'\n';
				cout.flush();
				return 0;
			}
		}
		cout<<n<<'\n';
		cout.flush();
	}
	else{
		for(int i=1;i<s.size();i++){
			if(s[i]=='1'){
				cout<<q[i+1].r<<'\n';
				cout.flush();
				return 0;
			}
		}
		cout<<n<<'\n';
		cout.flush();
	}
	return 0;
}