#include<bits/stdc++.h>
using namespace std;
long long T,a,b,c,d,e,f,aa,bb,cc,dd,ee,ff,x,y,xx,yy,ans;
void dfs(long long a,long long b,long long c,long long d,long long e,long long f,long long g){
	if((a-c)==(aa-cc)&&(a-e)==(aa-ee)&&(c-e)==(cc-ee)&&(b-d)==(bb-dd)&&(b-f)==(bb-ff)&&(d-f)==(dd-ff)){
		x=(b-d)*(a-e)-(a-c)*(b-f),y=(b-bb)*(a-e)-(a-aa)*(b-f);
		if(y%x==0){
			xx=y/x;
			if(a-e!=0){
				x=a-e,y=(a-aa)-(a-c)*xx;
				if(y%x==0){
					yy=y/x;
					if((xx-yy)%3==0)ans=1;
				}
			}
			else{
				x=b-f,y=(b-bb)-(b-d)*xx;
				if(y%x==0){
					yy=y/x;
					if((xx-yy)%3==0)ans=1;
				}
			}
		}
	}
	if(g<=5){
		dfs(c+e-a,d+f-b,c,d,e,f,g+1),dfs(a,b,a+e-c,b+f-d,e,f,g+1),dfs(a,b,c,d,a+c-e,b+d-f,g+1);
	}
}
int main(){
	cin>>T;
	while(T--){
		cin>>a>>b>>c>>d>>e>>f>>aa>>bb>>cc>>dd>>ee>>ff,ans=0,dfs(a,b,c,d,e,f,0);
		cout<<(ans?"Yes":"No")<<endl;
	}
    return 0;
}
