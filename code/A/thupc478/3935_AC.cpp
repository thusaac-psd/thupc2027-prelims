#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
char a[N],b[N];
int ta[27],tb[27];
int main(){
	int T;
	scanf("%d",&T);
	while(T--){
		scanf("%s",a+1);
		scanf("%s",b+1);
		int lena=strlen(a+1);
		int lenb=strlen(b+1);
		for(int i=0;i<=26;i++){
			ta[i]=tb[i]=0;
		}
		for(int i=1;i<=lena;i++){
			ta[a[i]-'a']++;
		}
		for(int i=1;i<=lenb;i++){
			tb[b[i]-'a']++;
		}
		bool flag=true;
		for(int i=0;i<=26;i++){
			if(ta[i]%2!=tb[i]%2){
				flag=false;
			}
		}
		printf("%d",flag);
	}
}