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
const int maxn=300020;
int n,v[maxn];
stack<int> res;
void get2(int mid,int trs){
	res.push(mid);
	v[mid]^=1;v[trs]^=1;
	// printf("%3d  ",mid);
	// for(int i=1;i<=n;i++)
	// 	putchar(v[i]+48);
	// putchar(10);
}
void get3(int mid,int l,int r){
	res.push(mid);
	v[mid]^=1;v[l]^=1;v[r]^=1;
	// printf("%3d  ",mid);
	// for(int i=1;i<=n;i++)
	// 	putchar(v[i]+48);
	// putchar(10);
}
void Work(){
	n=read();
	for(int i=1;i<=n;i++){
		int c;
		while((c=getchar())!='0'&&c!='1');
		v[i]=c^48;
	}
	int tl=-1,tr;
	if(v[1]==v[2])tl=1;
	if(v[n-1]==v[n])tl=n;
	if(v[1]==v[2]&&v[1])tl=1;
	for(int i=2;i<n;i++)
		if(v[i]==v[i-1]&&v[i]==v[i+1])
			if(tl<=1||tl==n||(v[i]==0&&v[tl]))
				tl=i;
	if(tl==-1){
		puts("-1");
		return;
	}
	tr=tl;
	while(tr<n&&v[tr+1]==v[tr])tr++;
	while(tl>1&&v[tl-1]==v[tl])tl--;
	while(!res.empty())res.pop();
	if(tr-tl+1==2){
		if(tl==1) get2(1,2);
		else get2(n,n-1);
		while(tr<n&&v[tr+1]==v[tr])tr++;
		while(tl>1&&v[tl-1]==v[tl])tl--;
	}
	if(v[tr]){
		if(tl==1){
			get3(tr-1,tr-2,tr);
			tl=tr-2;
		}
		else{
			get3(tl+1,tl,tl+2);
			tr=tl+2;
		}
		while(tr<n&&v[tr+1]==v[tr])tr++;
		while(tl>1&&v[tl-1]==v[tl])tl--;
	}
	while(tl>1||tr<n){
		if(tl>3&&v[tl-1]&&v[tl-2]&&v[tl-3])
			get3(tl-2,tl-1,tl-3);
		else if(tr<=n-3&&v[tr+1]&&v[tr+2]&&v[tr+3])
			get3(tr+2,tr+1,tr+3);
		else if(tr<=n-2&&tl>1&&v[tr+1]&&v[tr+2]){
			get3(tl+1,tl,tr);
			get3(tr+1,tr,tr+2);
			get3(tl,tl-1,tl+1);
		}
		else if(tl>2&&tr<n&&v[tl-1]&&v[tl-2]){
			get3(tr-1,tl,tr);
			get3(tl-1,tl-2,tl);
			get3(tr,tr-1,tr+1);
		}
		else if(tl>1&&tr<n)
			if(tl==2&&tr==n-1){
				get3(3,2,n-1);
				get3(2,1,3);
				get2(n,n-1);
			}
			else if(tl>2){
				get3(tl+1,tl,tr);
				get3(tl,tl-1,tl+1);
				tr--;
			}
			else{
				get3(tr-1,tl,tr);
				get3(tr,tr-1,tr+1);
				tl++;
			}
		else if(tl==1)
			if(v[tr+2]){
				get3(2,1,tr);
				get3(tr+1,tr,tr+2);
				get2(1,2);
			}
			else{
				get2(tr-1,tr);
				get3(tr,tr-1,tr+1);
			}
		else
			if(v[tl-2]){
				get3(n-1,tl,n);
				get3(tl-1,tl-2,tl);
				get2(n,n-1);
			}
			else{
				get2(tl+1,tl);
				get3(tl,tl-1,tl+1);
			}
		while(tr<n&&v[tr+1]==v[tr])tr++;
		while(tl>1&&v[tl-1]==v[tl])tl--;
	}
	if(res.size()>n-1)exit(1);
	out(res.size());
	putchar(10);
	while(!res.empty()){
		int x=res.top();res.pop();
		out(x);
		putchar(32);
	}
	putchar(10);
}
int main(){
	for(int T=read();T;--T)Work();
	return 0;
}