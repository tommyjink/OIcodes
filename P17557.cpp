#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define lowbit(x) (x&(-x))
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
bool cal2()
{
    int t=inv(x,y,1);
    int l=t&(1ll<<15)-1,h=l<<15;
    l=l&t,h=h&t;
    for(int i=0;i<M;i++)
        buc[i]=-1;
    for(int j=h;;j=(j-1)&h)
    {
        buc[((t-j)%y+y)%y]=j;
        if(!j)break;
    }
    for(int i=l;;i=(i-1)&l)
    {
        if(buc[i%y]!=-1)
        {
            int u=i+buc[i%y];
            int v=x-u;
            int c=inv(((-t)%y+y)%y,y,30);
            int w=c*(1ll<<30);
            cout<<"Yes"<<endl;
            cout<<"2"<<endl<<(u+w)*d<<" "<<(u+v)*d<<endl;
            return true;
        }
        if(!i)break;
    }
    return false;
}
void cal3()
{
    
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
    int t;cin>>t;
    while(t--)solve();
    return 0;
}