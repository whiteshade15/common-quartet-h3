// Complete enumeration, up to relabelling of leaves and permutation of the trees, of
// triples of unrooted binary trees on n leaves having no common quartet topology.
// Tree = insertion code: rooted at leaf 0; leaf k (k>=2) is inserted on the edge above node s_k.
// Node ids: leaf j -> j ; internal node created with leaf j -> 16+j.
// usage: ./enum Nmax   (writes level_n.bin while n<=Nmax)
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef unsigned long long u64; typedef unsigned __int128 K; typedef unsigned char u8;
typedef bitset<512> W; // C(n,3)<=512 for n<=15
struct T{int n; int par[32]; int ch[32][2];};
// edge order when k leaves 0..k-1 exist: leaves 1..k-1 ->0..k-2 ; internals 2..k-1 -> k-1..2k-4
static inline int e2i(int s,int k){return s<16? s-1 : (k-1)+(s-16-2);}
static inline int i2e(int i,int k){return i<k-1? i+1 : 16+2+(i-(k-1));}
static void ins(T&t,int k,int s){int I=16+k,p=t.par[s];t.par[I]=p;if(p>0){if(t.ch[p][0]==s)t.ch[p][0]=I;else t.ch[p][1]=I;}t.par[s]=I;t.par[k]=I;t.ch[I][0]=s;t.ch[I][1]=k;t.n=k+1;}
static void initT(T&t){memset(&t,0,sizeof t);t.n=2;t.par[1]=0;}
static T dec(u64 c,int n){int s[16];for(int k=n-1;k>=2;k--){s[k]=c%(2*k-3);c/=(2*k-3);}T t;initT(t);for(int k=2;k<n;k++)ins(t,k,i2e(s[k],k));return t;}
static u64 enc(const T&t,const int*lab){ // lab[old leaf]=new label; any new root
  int n=t.n; // reroot at the old leaf r with lab 0
  int r=0;for(int i=0;i<n;i++)if(lab[i]==0)r=i;
  // adjacency-free walk: build rooted structure by recursion on neighbours
  struct R{const T&t;const int*lab;int mn[64],a[64],b[64],leaf[64];int cnt=0;
    int go(int v,int from){int me=cnt++;if(v<16){mn[me]=lab[v];leaf[me]=1;return me;}leaf[me]=0;int c[2],m=0;int nb[3]={t.par[v],t.ch[v][0],t.ch[v][1]};
      for(int j=0;j<3;j++)if(nb[j]!=from)c[m++]=go(nb[j],v);
      if(mn[c[0]]<mn[c[1]]){a[me]=c[0];b[me]=c[1];}else{a[me]=c[1];b[me]=c[0];}mn[me]=mn[a[me]];return me;}
  } w{t,lab};
  int start = r==0? (t.n==2?1: ({int x=0;for(int v=1;v<32;v++)if((v<n||(v>=18&&v<16+n))&&t.par[v]==0){x=v;break;}x;})) : t.par[r];
  w.go(start,r);
  int node[16];for(int i=0;i<w.cnt;i++)if(!w.leaf[i])node[w.mn[w.b[i]]]=i;
  u64 c=0;for(int k=2;k<n;k++){int u=w.a[node[k]];while(!w.leaf[u]&&w.mn[w.b[u]]>k)u=w.a[u];int s=w.leaf[u]?w.mn[u]:16+w.mn[w.b[u]];c=c*(2*k-3)+e2i(s,k);}
  return c;}
static void dist(const T&t,u8 D[16][16],u8 ND[32][16]){int n=t.n;int dep[32];auto depth=[&](int v){int d=0;while(v!=0){v=t.par[v];d++;}return d;};
  for(int v=0;v<32;v++){bool ok=v<n||(v>=18&&v<16+n);if(!ok)continue;dep[v]=depth(v);}
  for(int v=0;v<32;v++){bool ok=v<n||(v>=18&&v<16+n);if(!ok)continue;for(int a=0;a<n;a++){int x=v,y=a;while(x!=y){if(dep[x]>=dep[y])x=t.par[x];else y=t.par[y];}ND[v][a]=dep[v]+dep[a]-2*dep[x];}}
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)D[a][b]=ND[a][b];}
static inline u64 mx(u64 x){x^=x>>31;x*=0x9E3779B97F4A7C15ULL;x^=x>>29;x*=0xBF58476D1CE4E5B9ULL;x^=x>>32;return x;}
struct Canon{int n;const T*t[3];K best;int aut;u64 P;u64 w[3];const u8(*D[3])[16];int ord[3];
  void refine(u64*c){int prev=-1;for(int it=0;it<n;it++){u64 d[16];for(int a=0;a<n;a++){u64 s=0;for(int b=0;b<n;b++)if(b!=a)s+=mx(c[b]+D[ord[0]][a][b]*0x100000001b3ULL+D[ord[1]][a][b]*0x1000193000001ULL*31+D[ord[2]][a][b]*0xc2b2ae3d27d4eb4fULL);d[a]=mx(c[a]*3+s);}
      memcpy(c,d,8*n);u64 q[16];memcpy(q,c,8*n);sort(q,q+n);int k=unique(q,q+n)-q;if(k==n||k==prev)break;prev=k;}}
  void rec(u64*c){refine(c);int o[16];iota(o,o+n,0);sort(o,o+n,[&](int a,int b){return c[a]<c[b];});int tie=-1;for(int i=0;i+1<n;i++)if(c[o[i]]==c[o[i+1]]){tie=i;break;}
    if(tie<0){int lab[16];for(int i=0;i<n;i++)lab[o[i]]=i;K k=0;for(int j=0;j<3;j++)k=k*P+enc(*t[ord[j]],lab);if(aut==0||k<best){best=k;aut=1;}else if(k==best)aut++;return;}
    for(int i=tie;i<n&&c[o[i]]==c[o[tie]];i++){u64 e[16];memcpy(e,c,8*n);e[o[i]]^=0x5555123456789abcULL;rec(e);}}
  K run(const T*a,const u8 DD[3][16][16]){n=a[0].n;P=1;for(int k=2;k<n;k++)P*=2*k-3;aut=0;for(int j=0;j<3;j++){t[j]=a+j;D[j]=DD[j];u64 s=0;for(int x=0;x<n;x++){u64 r=0;for(int y=0;y<n;y++)if(y!=x)r+=mx(DD[j][x][y]+77);s+=mx(r);}w[j]=s;}
    int p[3]={0,1,2};do{if(w[p[0]]<=w[p[1]]&&w[p[1]]<=w[p[2]]){memcpy(ord,p,sizeof p);u64 c[16];for(int i=0;i<n;i++)c[i]=1;rec(c);}}while(next_permutation(p,p+3));return best;}
};
int main(int argc,char**argv){int N=atoi(argv[1]);vector<K> L;{T t[3];for(auto&x:t){initT(x);ins(x,2,1);}L={0};}
  for(int n=3;n<=N;n++){u64 P=1;for(int k=2;k<n;k++)P*=2*k-3;K P2=P;int E=2*n-3;
    { // stats: labelled count via orbit sizes
      if(n<=9){double tot=0;
#pragma omp parallel for reduction(+:tot) schedule(dynamic,1024)
      for(size_t i=0;i<L.size();i++){T t[3];K c=L[i];for(int j=2;j>=0;j--){t[j]=dec((u64)(c%P2),n);c/=P2;}u8 D[3][16][16],ND[32][16];for(int j=0;j<3;j++)dist(t[j],D[j],ND);Canon C;K k=C.run(t,D);if(k!=L[i]){puts("CANON ERROR");exit(1);}double f=6;for(int q=2;q<=n;q++)f*=q;tot+=f/C.aut;}
      printf("n=%d classes=%zu ordered labelled triples=%.0f\n",n,L.size(),tot);}
      else printf("n=%d classes=%zu\n",n,L.size());fflush(stdout);
      char fn[64];sprintf(fn,"level_%d.bin",n);FILE*f=fopen(fn,"wb");fwrite(L.data(),16,L.size(),f);fclose(f);}
    if(n==N||L.empty())break;
    const int S=256;vector<vector<K>> sh(S);vector<omp_lock_t> lk(S);for(auto&l:lk)omp_init_lock(&l);atomic<u64> kids{0};
    if(n*(n-1)*(n-2)/6>512){puts("n too large");return 1;}
#pragma omp parallel
    {vector<vector<K>> loc(S);auto flush1=[&](int s){omp_set_lock(&lk[s]);sh[s].insert(sh[s].end(),loc[s].begin(),loc[s].end());if(sh[s].size()>4000000&&sh[s].size()>sh[s].capacity()*0.9){sort(sh[s].begin(),sh[s].end());sh[s].erase(unique(sh[s].begin(),sh[s].end()),sh[s].end());}omp_unset_lock(&lk[s]);loc[s].clear();};
#pragma omp for schedule(dynamic,256)
    for(size_t i=0;i<L.size();i++){T t[3];K c=L[i];for(int j=2;j>=0;j--){t[j]=dec((u64)(c%P2),n);c/=P2;}
      static thread_local W B[3][32][3];for(int j=0;j<3;j++){u8 D[16][16],ND[32][16];dist(t[j],D,ND);
        for(int e=0;e<E;e++){int v=i2e(e,n),p=t[j].par[v];int dx[16];for(int a=0;a<n;a++)dx[a]=min(ND[v][a],ND[p][a]);
          W b[3];int q=0;for(int x=0;x<n;x++)for(int y=x+1;y<n;y++)for(int z=y+1;z<n;z++,q++){int s0=dx[x]+D[y][z],s1=dx[y]+D[x][z],s2=dx[z]+D[x][y];
            // insertion point sits mid-edge: s = true-2 for all, ordering preserved up to parity: use strict minimum
            int m= s0<s1? (s0<s2?0:2):(s1<s2?1:2);b[m].set(q);}
          for(int g=0;g<3;g++)B[j][e][g]=b[g];}}
      for(int a=0;a<E;a++)for(int b=0;b<E;b++){W x0=B[0][a][0]&B[1][b][0],x1=B[0][a][1]&B[1][b][1],x2=B[0][a][2]&B[1][b][2];
        for(int d=0;d<E;d++)if(((x0&B[2][d][0])|(x1&B[2][d][1])|(x2&B[2][d][2])).none()){T u[3]={t[0],t[1],t[2]};ins(u[0],n,i2e(a,n));ins(u[1],n,i2e(b,n));ins(u[2],n,i2e(d,n));
          u8 DD[3][16][16],ND[32][16];for(int j=0;j<3;j++)dist(u[j],DD[j],ND);Canon C;K k=C.run(u,DD);kids++;int s=mx((u64)k^(u64)(k>>64))&(S-1);loc[s].push_back(k);if(loc[s].size()>=4096)flush1(s);}}
    }
    for(int s=0;s<S;s++)flush1(s);}
    vector<K>().swap(L);
#pragma omp parallel for schedule(dynamic)
    for(int s=0;s<S;s++){sort(sh[s].begin(),sh[s].end());sh[s].erase(unique(sh[s].begin(),sh[s].end()),sh[s].end());}
    size_t tot=0;for(auto&v:sh)tot+=v.size();L.reserve(tot);for(auto&v:sh){L.insert(L.end(),v.begin(),v.end());vector<K>().swap(v);}
    printf("  children %llu\n",(unsigned long long)kids);fflush(stdout);}
}
