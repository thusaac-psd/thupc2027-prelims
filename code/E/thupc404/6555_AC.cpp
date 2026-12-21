#include <cstdio>
#include <iostream>
using namespace std;
int n;
int acnt;
int ansl[100005],ansr[100005];
int dy[400005];
bool fx[400005];
char hd[100005];
void print_ans(){
	printf("%d\n",acnt);
	for(int i=1;i<=acnt;i++){
		printf("%d %d\n",ansl[i],ansr[i]);
	}
	fflush(stdout);
	scanf("%s",hd+1);
}
signed main(){
	scanf("%d",&n);
	acnt++;
	ansl[acnt]=1;
	ansr[acnt]=(1+n)>>1;
	int zxl=-1;
	int zxr=-1;
	for(int i=2;i<=n-i+1;i++){
		acnt++;
		ansl[acnt]=i;
		ansr[acnt]=n-i+1;
		if(n-i+1-i<=1){
			zxl=i;
			zxr=n-i+1;
		}
	}
	print_ans();
	bool yda=false;
	for(int i=acnt;i>=2;i--){
		//printf("i:%d\n",i);
		//cerr<<"i:"<<i<<endl;
		if(hd[i]=='1'){
			yda=true;
			break;
		}
		else{
			zxl--;
			zxr++;
		}
	}
	if(yda){
		if(hd[1]=='1'){
			printf("%d\n",zxl);
		}
		else{
			printf("%d\n",zxr);
		}
	}
	else{
		if(hd[1]=='1'){
			printf("%d\n",1);
		}
		else{
			printf("%d\n",n);
		}
	}
	fflush(stdout);
	return 0;
}
