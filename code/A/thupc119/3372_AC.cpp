#include<bits/stdc++.h>
#define N 5000000
 
 
char a[N];
char b[N];
int p[30],q[30];

inline void solve(){
	scanf("%s",a + 1);
	scanf("%s",b + 1);
	int n = std::strlen(a + 1);
	int m = std::strlen(b + 1);
	for(int i = 0;i <= 29;++i)p[i] = q[i] = 0;
	for(int i = 1;i <= n;++i)p[a[i] - 'a'] ++ ;
	for(int i = 1;i <= m;++i)q[b[i] - 'a'] ++ ;
	for(int i = 0;i <= 29;++i)
	if(p[i] % 2 != q[i] % 2){std::cout<<0;return;}
	std::cout<<1;
}

int main(){
	int _;
	scanf("%d",&_);
	while(_ -- )solve();
}