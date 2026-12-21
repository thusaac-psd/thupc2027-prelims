#include<bits/stdc++.h>
#define int long long
#define ps putchar(32)
#define el putchar(10)

using namespace std;

inline int read(){
	int f=1,x=0;char ch=getchar();
	while(!isdigit(ch)){if(ch==45)f=-1;ch=getchar();}
	while(isdigit(ch))x=x*10+ch-48,ch=getchar();
	return(f==1)?x:-x;
} 
void write(int x){
	if(x<0)putchar(45),x=-x;
	if(x>9)write(x/10);
	putchar(x%10+48);
}

const int N=3e6+5;
string ans;
signed main(){
	int n;cin>>n;
	int bs=(n+1)/2;
	cout<<(n+1)/2<<"\n";
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<' '<<bs<<'\n';bs++;
	}fflush(stdout);
	string s;cin>>s;s=" "+s;
	if(s[1]=='0'){
		int ans=(n+1)/2,cnt=n;
		for(;s[ans]=='1';ans--)cnt--;
		cout<<cnt<<'\n';
	}else{
		int ans=1,cnt=0;
		for(;s[ans]=='1';ans++)cnt++;
		cout<<cnt<<'\n';
	}
	return 0;
}