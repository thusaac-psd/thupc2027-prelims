#include <iostream>
using namespace std;
long long t,nowx,nowy;
long long tmp[3];
long long mym[3];
long long myn[3];
long long sx[4];
long long sy[4];
long long tx[4];
long long ty[4];
long long m[3];
long long n[3];
long long cx,cy,rx,ry;
long long ans[3][3] = {{0,1,2},{1,2,0},{2,0,1}};
bool init()
{
    cx = sx[1]-sx[0];
    cy = sy[1]-sy[0];
    rx = sx[2]-sx[1];
    ry = sy[2]-sy[1];
    //for(long i = 0;i < 3;i++)
    //    cout<<sx[i]<<" "<<sy[i]<<" ";
    //cout<<endl;
    if(rx == 0||(cx*ry-rx*cy) == 0)
        return true;
    return false;
}
int main()
{
    cin>>t;
    while(t--)
    {
        for(long long i = 0;i < 3;i++)
            cin>>sx[i]>>sy[i];
        for(long long i = 0;i < 3;i++)
            cin>>tx[i]>>ty[i];
        if(init())
        {
            sx[3] = sx[0];
            sy[3] = sy[0];
            for(long long i = 0;i < 3;i++)
                sx[i] = sx[i+1];
            for(long long i = 0;i < 3;i++)
                sy[i] = sy[i+1];
            tx[3] = tx[0];
            ty[3] = ty[0];
            for(long long i = 0;i < 3;i++)
                tx[i] = tx[i+1];
            for(long long i = 0;i < 3;i++)
                ty[i] = ty[i+1];
        }
        if(init())
        {
            sx[3] = sx[0];
            sy[3] = sy[0];
            for(long long i = 0;i < 3;i++)
                sx[i] = sx[i+1];
            for(long long i = 0;i < 3;i++)
                sy[i] = sy[i+1];
            tx[3] = tx[0];
            ty[3] = ty[0];
            for(long long i = 0;i < 3;i++)
                tx[i] = tx[i+1];
            for(long long i = 0;i < 3;i++)
                ty[i] = ty[i+1];
        }
        if(init())
        {
            sx[3] = sx[0];
            sy[3] = sy[0];
            sx[0] = sx[1];
            sy[0] = sy[1];
            sx[1] = sx[3];
            sy[1] = sy[3];
            tx[3] = tx[0];
            ty[3] = ty[0];
            tx[0] = tx[1];
            ty[0] = ty[1];
            tx[1] = tx[3];
            ty[1] = ty[3];
        }
        if(init())
        {
            sx[3] = sx[0];
            sy[3] = sy[0];
            for(long long i = 0;i < 3;i++)
                sx[i] = sx[i+1];
            for(long long i = 0;i < 3;i++)
                sy[i] = sy[i+1];
            tx[3] = tx[0];
            ty[3] = ty[0];
            for(long long i = 0;i < 3;i++)
                tx[i] = tx[i+1];
            for(long long i = 0;i < 3;i++)
                ty[i] = ty[i+1];
        }
        if(init())
        {
            sx[3] = sx[0];
            sy[3] = sy[0];
            for(long long i = 0;i < 3;i++)
                sx[i] = sx[i+1];
            for(long long i = 0;i < 3;i++)
                sy[i] = sy[i+1];
            tx[3] = tx[0];
            ty[3] = ty[0];
            for(long long i = 0;i < 3;i++)
                tx[i] = tx[i+1];
            for(long long i = 0;i < 3;i++)
                ty[i] = ty[i+1];
        }
        init();
        nowx = -sx[0];
        nowy = -sy[0];
        for(long long i = 0;i < 3;i++)
        {
            sx[i]+=nowx;
            sy[i]+=nowy;
            tx[i]+=nowx;
            ty[i]+=nowy;
        }
        cx = sx[1]-sx[0];
        cy = sy[1]-sy[0];
        rx = sx[2]-sx[1];
        ry = sy[2]-sy[1];
        for(long long i = 0;i < 3;i++)
        {
            mym[i] = (cx*sy[i]-rx*sx[i])/(cx*ry-rx*cy);
            myn[i] = (sy[i]-mym[i]*ry)/rx;
        }
        for(long i = 0;i < 3;i++)
        {
            tmp[i] = ans[myn[i]%3][mym[i]%3]-i;
        }
        for(long long i = 0;i < 3;i++)
        {
            m[i] = (cx*ty[i]-rx*tx[i])/(cx*ry-rx*cy);
            n[i] = (ty[i]-m[i]*ry)/rx;
        }
        for(long long i = 0;i < 3;i++)
            if(n[i]*rx+m[i]*ry != ty[i]||n[i]*cx+m[i]*cy != tx[i])
                goto out;
        if((m[0] == m[1]&&m[1] == m[2])||(n[0] == n[1]&&n[1] == n[2]))
            goto out;
        if(n[0]-n[1]>1||n[0]-n[1]<-1||n[0]-n[2]>1||n[0]-n[2]<-1||n[2]-n[1]>1||n[2]-n[1]<-1)
            goto out;
        if(m[0]-m[1]>1||m[0]-m[1]<-1||m[0]-m[2]>1||m[0]-m[2]<-1||m[2]-m[1]>1||m[2]-m[1]<-1)
            goto out;
        for(long long i = 0;i < 3;i++)
            if(ans[(n[i]+3000000000)%3][(m[i]+3000000000)%3] != i+tmp[i])
                goto out;
        cout<<"yes"<<endl;
        continue;
        out:;
        cout<<"no"<<endl;
    }
    return 0;
}
//long long long long