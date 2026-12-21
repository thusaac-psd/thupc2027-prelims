#include<bits/stdc++.h>
using namespace std;
const int max_n=2e6+5;
int n,topa,topb;
char sta[max_n],stb[max_n];
string s,t;
map<char,int> a,b;
map<char,bool> vis;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-48;
		ch=getchar();
	}
	return x*f;
}
int main(){
	n=read();
	for(int z=1;z<=n;z++){
		cin>>s;
		cin>>t;
		int sn=s.size(),tn=t.size();
		if((sn%2)!=(tn%2)){
			putchar('0');
			continue;
		}
		a.clear();
		b.clear();
		vis.clear();
		topa=0,topb=0;
		for(int i=0;i<sn;i++){
			a[s[i]]++;
			sta[++topa]=s[i];
			if(topa>2){
				if(sta[topa]==sta[topa-2]){
					char tmp=sta[topa-1];
					topa-=3;
					a[s[i]]-=2;
					sta[++topa]=tmp;
				}
			}
		}
		for(int i=0;i<tn;i++){
			b[t[i]]++;
			stb[++topb]=t[i];
			if(topb>2){
				if(stb[topb]==stb[topb-2]){
					char tmp=stb[topb-1];
					topb-=3;
					b[t[i]]-=2;
					stb[++topb]=tmp;
				}
			}
		}
		bool f=true;
		for(char ch='a';ch<='z';ch++){
			if(!a[ch]&&b[ch]>0||!b[ch]&&a[ch]>0){
				if((a[ch]&1)||(b[ch]&1)){
					putchar('0');
					f=false;
					break;
				}
				vis[ch]=true;
			}
		}
		if(f){
			if(topa!=topb){
				putchar('0');
				continue;
			}
			int al=1,bl=1;
			while(vis[sta[al]]){
				al++;
			}
			for(;bl<=topb;bl++){
				if(vis[stb[bl]]){
					continue;
				} 
				if(stb[bl]==sta[al]){
					break;
				}
			}
			bool ff=true;
			for(;al<=topa;al++){
				while(vis[sta[al]]){
					al++;
				}
				if(sta[al]!=stb[bl]){
					putchar('0');
					ff=false;
					break;
				}
				bl++;
				while(vis[stb[bl]]){
					bl++;
				}
				if(bl>topb){
					bl=1;
				}
			}
			if(ff){
				putchar('1');
			}
			else{
				putchar('0'); 
			}
		}
	}
	puts("");
	return 0;
}