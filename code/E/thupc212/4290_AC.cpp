#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1000010;
inline ll read(){
	ll x=0,y=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') y=-y;
		c=getchar();
	}
	while('0'<=c&&c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*y;
}
void write(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) write(x/10);
	putchar('0'+x%10);
}
ll n;
string s;

int main(){
	n=read();
	if(n%2==0){
		write(n/2),putchar('\n');
		for(int i=2,j=n/2+1;j<=n;i++,j++) write(i),putchar(' '),write(j),putchar('\n');
		fflush(stdout),cout.flush();
		cin>>s;
		
		ll st=-1;
		for(int i=0;i<s.size();i++) if(s[i]=='1'){st=i;break;}
		if(st==-1){write(1),putchar('\n');return 0;}
		
		if(st==0){
			st=-1;
			for(int i=0;i<s.size();i++) if(s[i]=='0'){st=i;break;}
			if(st==-1) write(n/2+1),putchar('\n');
			else write(st+1),putchar('\n');
		}
		else{
			write(st+n/2+1),putchar('\n');
		}
	}
	else{
		write((n+1)/2),putchar('\n');
		for(int i=2,j=(n+1)/2+1;j<=n;i++,j++) write(i),putchar(' '),write(j),putchar('\n');
		write((n+1)/2+1),putchar(' '),write((n+1)/2+1),putchar('\n');
		fflush(stdout),cout.flush();
		cin>>s;
		
		if(s[s.size()-1]=='1'){write((n+1)/2+1),putchar('\n');return 0;}
		
		ll st=-1;
		for(int i=0;i<s.size();i++) if(s[i]=='1'){st=i;break;}
		if(st==-1){write(1),putchar('\n');return 0;}
		
		if(st==0){
			st=-1;
			for(int i=0;i<s.size();i++) if(s[i]=='0'){st=i;break;}
			write(st+1),putchar('\n');
		}
		else{
			write(st+(n+1)/2+1),putchar('\n');
		}
	}
	return 0;
}