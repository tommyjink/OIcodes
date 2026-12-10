#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=2e5+10,INF=1e18;
int n,tot,head[N];
int b[N],s[N],ans=0;
struct node
{
    int to,next,val;
}e[N*2];
void add(int x,int y,int val)
{
    e[++tot]=(node){y,head[x],val};
    head[x]=tot;
}
void dfs(int x,int fa,int lst)
{
    int mx=lst;
    s[x]=lst;
    for(int i=head[x];i;i=e[i].next)
    {
        int v=e[i].to;
        if(v==fa)continue;
        dfs(v,x,e[i].val);
        s[x]+=e[i].val;
        mx=max(mx,e[i].val);
    }
    b[x]=min(s[x]/2,s[x]-mx);
}
void dfs1(int x,int fa,int lst)
{
    ans+=lst;
    for(int i=head[x];i;i=e[i].next)
    {
        int v=e[i].to;
        if(v==fa)continue;
        dfs1(v,x,e[i].val);
    }
    int c=min({b[x],b[fa],lst});
    b[x]-=c,b[fa]-=c;
    ans-=2*c;
}
void solve()
{
    cin>>n;
    ans=tot=0;
    for(int i=1;i<=n;i++)
        head[i]=0;
    for(int i=1;i<n;i++)
    {
        int x,y,w;
        cin>>x>>y>>w;
        add(x,y,w);
        add(y,x,w);
    }
    dfs(1,0,0);
    dfs1(1,0,0);
    cout<<ans<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}