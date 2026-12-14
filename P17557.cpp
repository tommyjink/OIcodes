#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define lowbit(x) (x&(-x))
#define ll __int128
using namespace std;
const int N=31,M=1<<15;
int x,y,d,buc[M];
int inv(int x,int y,int k)//res = x * 2^-k mod y
{
    while(k--)
    {
        if(x&1)x=(x+y)>>1;
        else x>>=1;
    }
    return x;
}
int vis[M],tim;
bool cal2()
{
    int t=inv(x,y,1)%y,u=-1;
    if((t&x)==t)u=t;
    else if(y>=M)
    {
        for(int i=t;i<=x/2;i+=y)
            if((i&x)==i)
            {
                u=i;
                break;
            }
    }
    else
    {
        int l=x&(M-1),h=x-l;
        tim++;
        for(int i=0;;i=(i-l)&l)
        {
            int r=(unsigned)i%(unsigned)y;
            vis[r]=tim;
            buc[r]=i;
            if(r==t)
            {
                u=i;
                break;
            }
            if(i==l)break;
        }
        for(int j=h;j&&u==-1;j=(j-1)&h)
        {
            int r=t-(int)((unsigned)j%(unsigned)y);
            if(r<0)r+=y;
            if(vis[r]==tim)u=j+buc[r];
        }
    }
    if(u==-1)return false;
    int v=x-u,w=inv(y-t,y,30)<<30;
    cout<<"Yes"<<endl<<2<<endl;
    cout<<(u+w)*d<<" "<<(v+w)*d<<endl;
    return true;
}
void write(ll x)
{
    if(x>=10)write(x/10);
    cout<<char('0'+x%10);
}
void cal3()
{
    ll c=inv(x,y,61),Q=c<<60;
    ll e=(-inv(x,y,31)+y)%y,P=e<<30;
    ll f=(-inv(x,y,91)+y)%y,R=f<<90;
    ll A=x+P+R,B=P+Q,C=Q+R;
    cout<<"Yes"<<endl;
    cout<<"3"<<endl;
    write(A*d);cout<<" ";
    write(B*d);cout<<" ";
    write(C*d);cout<<endl;
}
void solve()
{
    cin>>x>>y;
    if(x%y==0)
    {
        cout<<"Yes"<<endl;
        cout<<"1"<<endl<<x<<endl;
        return;
    }
    d=lowbit(y);
    if(x%d){cout<<"No"<<endl;return;}
    x/=d,y/=d;
    if(!cal2())cal3();
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    memset(buc,-1,sizeof(buc));
    int t;cin>>t;
    while(t--)solve();
    return 0;
}