#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int,int>
using namespace std;
const int N=3e5+10,M=1e9,INF=1e18;
const double pi=acos(-1.0);
int n,A,B,a[N],r[N];
int t[N*4];
long double f[N];
long double get(int i,int x)
{
    if(!i)return INF;
    return f[i]+(2*A*sin((a[x]-a[i])*(pi/M))+B);
}
void insert(int k,int l,int r,int L,int R,int d)
{
    int mid=(l+r)>>1;
    if(l>R||r<L)return;
    if(L<=l&&r<=R)
    {
        if(get(d,mid)<get(t[k],mid))swap(d,t[k]);
        if(!d||l==r)return;
        if(get(d,l)<get(t[k],l))insert(k*2,l,mid,L,R,d);
        else if(get(d,r)<get(t[k],r))insert(k*2+1,mid+1,r,L,R,d);
        return;
    }
    insert(k*2,l,mid,L,R,d);
    insert(k*2+1,mid+1,r,L,R,d);
}
long double query(int k,int l,int r,int x)
{
    long double res=get(t[k],x);
    int mid=(l+r)>>1;
    if(l==r)return res;
    if(x<=mid)return min(res,query(k*2,l,mid,x));
    else return min(res,query(k*2+1,mid+1,r,x));
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>A>>B;
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<n;i++)
        cin>>r[i];
    cout<<fixed<<setprecision(12);
    for(int i=2;i<=n;i++)
    {
        insert(1,1,n,i,r[i-1],i-1);
        f[i]=query(1,1,n,i);
        cout<<f[i]<<endl;
    }
    return 0;
}
