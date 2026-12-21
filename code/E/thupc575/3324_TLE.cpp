
#include<bits/stdc++.h>
int n;
const int maxn=1e5+5;
bool a[maxn];
signed main(){
	std::cin>>n;
	int len=(n+1)/2;
	for(int i=1,j=len;i<=len;i++,j++){
		std::cout<<i<<" "<<j<<"\n";
		std::cout.flush();
	}
	int max=0,min=1e9;
	for(int i=1;i<=len;i++){
		char c; std::cin>>c;
		a[i]=c-'0';
		if(a[i]) max=std::max(max,i);
		if(a[i]) min=std::min(min,i);
	}
	if(min>len and max==0){
		std::cout<<n<<'\n';
		std::cout.flush();
	}
	else{
		if(min==1) std::cout<<max<<"\n";
		else std::cout<<min+len-1<<"\n";
		std::cout.flush();
	}
}