#include<bits/stdc++.h>
using namespace std;
const int N=30;
int T,ta[N],tb[N];
string a,b;
bool check(){
	for(int i=1;i<=26;i++){
		if(ta[i]%2!=tb[i]%2) return 0;
	}
	return 1;
}
int main(){
	scanf("%d",&T);
	while(T--){
		memset(ta,0,sizeof ta);
		memset(tb,0,sizeof tb);
		cin>>a>>b;
		int lena=a.size(),lenb=b.size();
		for(int i=0;i<lena;i++) ta[a[i]-'a'+1]++;
		for(int i=0;i<lenb;i++) tb[b[i]-'a'+1]++;
		if(check()) printf("1");
		else printf("0");
	}
	return 0;
}