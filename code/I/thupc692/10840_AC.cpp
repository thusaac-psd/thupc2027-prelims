#include<bits/stdc++.h>
using namespace std;
const int maxn=4e6+5;
long long ax,ay,bx,by,cx,cy;
long long axx,ayy,bxx,byy,cxx,cyy;
long long kax,kay,bax,bay;
long long p1,p2;
void co()
{
	
	p1=((axx-ax)*bay-(ayy-ay)*bax)/(kax*bay-kay*bax);
	p2=((axx-ax)*kay-(ayy-ay)*kax)/(bax*kay-bay*kax);
	if(ax+p1*kax+p2*bax!=axx||ay+p1*kay+p2*bay!=ayy)
	{
		cout<<"NO\n";
		return;
	}
	
	//p2^ p1v
	if(bx+p1*kax+p2*bax==bxx&&by+p1*kay+p2*bay==byy&&cx+p1*kax+p2*bax==cxx&&cy+p1*kay+p2*bay==cyy)cout<<"YES\n";
	else if(bx+p1*kax+p2*bax+bax-kax==bxx&&by+p1*kay+p2*bay+bay-kay==byy&&cx+p1*kax+p2*bax==cxx&&cy+p1*kay+p2*bay==cyy)cout<<"YES\n";
	else if(bx+p1*kax+p2*bax+bax-kax==bxx&&by+p1*kay+p2*bay+bay-kay==byy&&cx+p1*kax+p2*bax-kax==cxx&&cy+p1*kay+p2*bay-kay==cyy)cout<<"YES\n";
	else if(bx+p1*kax+p2*bax-kax==bxx&&by+p1*kay+p2*bay-kay==byy&&cx+p1*kax+p2*bax-kax==cxx&&cy+p1*kay+p2*bay-kay==cyy)cout<<"YES\n";
	else if(bx+p1*kax+p2*bax-kax==bxx&&by+p1*kay+p2*bay-kay==byy&&cx+p1*kax+p2*bax-bax==cxx&&cy+p1*kay+p2*bay-bay==cyy)cout<<"YES\n";
	else if(bx+p1*kax+p2*bax==bxx&&by+p1*kay+p2*bay==byy&&cx+p1*kax+p2*bax-bax==cxx&&cy+p1*kay+p2*bay-bay==cyy)cout<<"YES\n";
	else cout<<"NO\n";
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		cin>>ax>>ay>>bx>>by>>cx>>cy;
		cin>>axx>>ayy>>bxx>>byy>>cxx>>cyy;
		kax=(bx+cx)-2*ax,kay=(by+cy)-2*ay;
		bax=2*cx-bx-ax,bay=2*cy-by-ay;
		co();
	}
} 
