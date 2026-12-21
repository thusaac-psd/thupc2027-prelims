#include<bits/stdc++.h>
using namespace std;
const int N=1e6+7;
int T;
char a[N],b[N];
void solve(){
	scanf(" %s %s",a,b);
	int la=strlen(a);
	int lb=strlen(b);
	string c,d;
	sort(a,a+la);
	sort(b,b+lb);
	for(int i=0;i<la;++i){
		if(c.empty()||c.back()!=a[i])
			c+=a[i];
		else
			c.pop_back();
	}
	for(int i=0;i<lb;++i){
		if(d.empty()||d.back()!=b[i])
			d+=b[i];
		else
			d.pop_back();
	}
	if(c==d)
		printf("1");
	else
		printf("0");
}
int main(){
	#ifdef alarm5854
	freopen("A.in","r",stdin);
	freopen("A.out","w",stdout);
	#endif
	scanf("%d",&T);
	while(T--)
		solve();
	return 0;
}