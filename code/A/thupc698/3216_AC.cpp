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
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;cin>>T;
	for(int OP=1;OP<=T;OP++){
		string a,b;int f=1;
		cin>>a>>b;
		int la=a.size(),lb=b.size();
		map<char,int>mpa,mpb;
		for(int i=0;i<la;i++)mpa[a[i]]++;
		for(int i=0;i<lb;i++)mpb[b[i]]++;
		for(char c='a';c<='z';c++)
			if(mpa[c]%2!=mpb[c]%2)f=0;
		if(f)ans+='1';else ans+='0';
	}cout<<ans<<'\n';
	return 0;
}