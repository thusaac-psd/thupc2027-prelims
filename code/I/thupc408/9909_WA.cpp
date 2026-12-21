#include<bits/stdc++.h>
using namespace std;
double mp[111][111];
double ans[111];
bool calc()
{
	long long n = 2;
    for(long long i=1;i<=n;i++){
        long long r=i;
        for(long long j=i+1;j<=n;j++)
            if(fabs(mp[r][i])<fabs(mp[j][i]))
                r=j;//find_the_biggest_number_of_the_first_column锛坅t present) 
        
        if(i!=r)swap(mp[i],mp[r]);//瀵规崲涓€琛屾垨涓€鍒?灞炰簬鎵炬渶澶у綋鍓嶇郴鏁扮殑鍏朵腑涓€姝ャ€傦紙杩欐牱灏卞彲浠ュ彧澶勭悊褰撳墠琛岀殑绯绘暟鍟︼紒锛?
        double div=mp[i][i];
        for(long long j=i;j<=n+1;j++)
            mp[i][j]/=div;
        for(long long j=i+1;j<=n;j++){
            div=mp[j][i];
            for(long long k=i;k<=n+1;k++)
                mp[j][k]-=mp[i][k]*div;
        }
    }
    ans[n]=mp[n][n+1];
    for(long long i=n-1;i>=1;i--){
        ans[i]=mp[i][n+1];
        for(long long j=i+1;j<=n;j++)
            ans[i]-=(mp[i][j]*ans[j]);
    }//鍥炲甫鎿嶄綔
	double k1 = ans[1]+1e-6, k2 = ans[2]+1e-6;
//	printf("%.10lf\n",k1);
//	printf("%.10lf\n",k2);
//	printf("%.10lf\n",floor(k1));
//	printf("%.10lf\n",floor(k2));
	if (k1-floor(k1+1e-6)>1e-5 || k2-floor(k2+1e-6)>1e-5 || ((long long)floor(k1) + 3000000000000ll)%3!=((long long)floor(k2) + 3000000000000ll)%3) return 0;
	return 1;
}//https://www.luogu.com.cn/article/uys2oiuh

void solve(){
	long long x1,y1,x2,y2,x3,y3;
	long long u1,v1,u2,v2,u3,v3;
	cin>>x1>>y1>>x2>>y2>>x3>>y3;
	cin>>u1>>v1>>u2>>v2>>u3>>v3;
	x1+=1000000000ll;
	y1+=1000000000ll;
	x2+=1000000000ll;
	y2+=1000000000ll;
	x3+=1000000000ll;
	y3+=1000000000ll;
	u1+=1000000000ll;
	v1+=1000000000ll;
	u2+=1000000000ll;
	v2+=1000000000ll;
	u3+=1000000000ll;
	v3+=1000000000ll;
	long long dx1=x1-x2,dy1=y1-y2;
	long long dx2=x1-x3,dy2=y1-y3;
	long long du1=u1-u2,dv1=v1-v2;
	long long du2=u1-u3,dv2=v1-v3;
//	cout<<dx1<<' '<<dy1<<'\n';
//	cout<<dx2<<' '<<dy2<<'\n';
//	cout<<du1<<' '<<dv1<<'\n';
//	cout<<du2<<' '<<dv2<<'\n';
	bool flag=0;
	if(dx1==du1 && dy1==dv1 && dx2==du2 && dy2==dv2)flag=1;
	if(dx1==-du2 && dy1==-dv2 && dx2==-du1 && dy2==-dv1)flag=1;
	if(dx1==du1 && dy1==dv1 && dx2==du1-du2 && dy2==dv1-dv2)flag=1;
	if(dx1==-du2 && dy1==-dv2 && dx2==du1-du2 && dy2==dv1-dv2)flag=1;
	if(dx1==du2-du1 && dy1==dv2-dv1 && dx2==-du1 && dy2==-dv1)flag=1;
	if(dx1==du2-du1 && dy1==dv2-dv1 && dx2==du2 && dy2==dv2)flag=1;
	/*
1
-1 -2 2 -1 7 2
-2 3 1 4 6 7
	*/
	//right?
	//cout<<flag<<'\n';
	if(flag){
		long long nx,ny;
		nx=x1-u1,ny=y1-v1;
		//dx1,dy1,dx2,dy2?
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
		nx=x2-u2,ny=y2-v2;
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
		nx=x3-u3,ny=y3-v3;
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
	}
	if(!flag)cout<<"No\n";
	else cout<<"Yes\n";
	//the shape won't change?!
	//how to confirm?
	//above can 
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	long long _;
	cin>>_;
	while(_--)solve(); 
    return 0;
}