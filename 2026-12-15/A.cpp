#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int,int>
using namespace std;

const int N=3e5+10;
const double k=acos(-1.0)/1e9;
int n,A,B,a[N],r[N],t[N<<2];
long double f[N];

double cost(int i,int j)
{
    return 2*A*sin((a[j]-a[i])*k)+B;
}

long double cal(int i,int j)
{
    return f[i]+cost(i,j);
}

void add(int p,int l,int h,int x)
{
    int mid=(l+h)>>1;
    if(x<l&&h<=r[x]){
        int &y=t[p];
        if(!y){
            y=x;
            return;
        }
        if(cal(x,mid)<cal(y,mid))swap(x,y);
        // 中点处落败的决策，编号较大只可能在左边更优，反之在右边
        if(x>y&&cal(x,l)<cal(y,l))add(p<<1,l,mid,x);
        if(x<y&&cal(x,h)<cal(y,h))add(p<<1|1,mid+1,h,x);
        return;
    }
    if(x<mid)add(p<<1,l,mid,x);
    if(r[x]>mid)add(p<<1|1,mid+1,h,x);
}

long double ask(int p,int l,int h,int x)
{
    long double ans=t[p]?cal(t[p],x):1e30L;
    if(l==h)return ans;
    int mid=(l+h)>>1;
    if(x<=mid)return min(ans,ask(p<<1,l,mid,x));
    return min(ans,ask(p<<1|1,mid+1,h,x));
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>A>>B;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<n;i++)cin>>r[i];
    cout<<fixed<<setprecision(12);
    for(int i=2;i<=n;i++){
        add(1,2,n,i-1);
        f[i]=ask(1,2,n,i);
        cout<<f[i]<<endl;
    }
    return 0;
}