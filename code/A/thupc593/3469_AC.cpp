#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
using namespace std;
int n,cnta[30],cntb[30],lena,lenb;
bool flag;
string a,b;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0); 
	cin>>n;while(n--){
		cin>>a>>b;flag=1;
		memset(cnta,0,sizeof(cnta));
		memset(cntb,0,sizeof(cntb));
		lena=a.size(),lenb=b.size();
		for(int i=0;i<lena;i++)cnta[a[i]-'a']++;
		for(int i=0;i<lenb;i++)cntb[b[i]-'a']++;
		for(int i=0;i<=25;i++)
			if(abs(cnta[i]-cntb[i])&1){
				cout<<0;flag=0;break;
			}
		if(flag)cout<<1;
	}
	return 0;
}