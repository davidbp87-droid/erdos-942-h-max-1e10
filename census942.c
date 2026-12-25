// Erdős #942: h(n) = #{powerful m in [n^2,(n+1)^2)} for 1<=n<=N.
// h(n) = 1 + #{(a,b): b>=2 squarefree, floor(a*b*sqrt(b)) = n}.
// Segmented over n in chunks; exact __int128 correction near integers.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

static uint64_t fnv = 1469598103934665603ULL;
static void fnv_byte(unsigned char x){ fnv ^= x; fnv *= 1099511628211ULL; }


// --- SHA-256 (public-domain style implementation) over h(1)..h(N) bytes ---
static uint32_t K256[64]={0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
static uint32_t H256[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
static unsigned char sha_buf[64]; static int sha_buflen=0; static uint64_t sha_total=0;
#define ROR(x,n) (((x)>>(n))|((x)<<(32-(n))))
static void sha_block(const unsigned char* p){
    uint32_t w[64];
    for(int i=0;i<16;i++) w[i]=(p[4*i]<<24)|(p[4*i+1]<<16)|(p[4*i+2]<<8)|p[4*i+3];
    for(int i=16;i<64;i++){uint32_t s0=ROR(w[i-15],7)^ROR(w[i-15],18)^(w[i-15]>>3);
        uint32_t s1=ROR(w[i-2],17)^ROR(w[i-2],19)^(w[i-2]>>10);
        w[i]=w[i-16]+s0+w[i-7]+s1;}
    uint32_t a=H256[0],b=H256[1],c=H256[2],d=H256[3],e=H256[4],f=H256[5],g=H256[6],h=H256[7];
    for(int i=0;i<64;i++){
        uint32_t S1=ROR(e,6)^ROR(e,11)^ROR(e,25);
        uint32_t ch=(e&f)^(~e&g);
        uint32_t t1=h+S1+ch+K256[i]+w[i];
        uint32_t S0=ROR(a,2)^ROR(a,13)^ROR(a,22);
        uint32_t mj=(a&b)^(a&c)^(b&c);
        uint32_t t2=S0+mj;
        h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
    }
    H256[0]+=a;H256[1]+=b;H256[2]+=c;H256[3]+=d;H256[4]+=e;H256[5]+=f;H256[6]+=g;H256[7]+=h;
}
static void sha_byte(unsigned char x){
    sha_buf[sha_buflen++]=x; sha_total++;
    if(sha_buflen==64){ sha_block(sha_buf); sha_buflen=0; }
}
static void sha_final_hex(char* out){
    uint64_t bits=sha_total*8;
    sha_byte(0x80);
    while(sha_buflen!=56) sha_byte(0);
    // append length manually without counting
    for(int i=7;i>=0;i--){ sha_buf[sha_buflen++]=(bits>>(8*i))&0xff; }
    sha_block(sha_buf);
    for(int i=0;i<8;i++) sprintf(out+8*i,"%08x",H256[i]);
}

int main(int argc,char**argv){
    uint64_t N = argc>1?strtoull(argv[1],NULL,10):100000000ULL;
    uint64_t CH = argc>2?strtoull(argv[2],NULL,10):20000000ULL;
    const char* recpath = argc>3?argv[3]:NULL;
    // b_max = floor(((N+1)^2-1)^(1/3)) + 1
    long double approx = powl((long double)(N+1), 2.0L/3.0L);
    uint64_t B = (uint64_t)approx + 2;
    while ((unsigned __int128)(B+1)*(B+1)*(B+1) < (unsigned __int128)(N+1)*(N+1)) B++;
    while ((unsigned __int128)B*B*B >= (unsigned __int128)(N+1)*(N+1)) B--;
    // squarefree sieve up to B
    unsigned char* sqf = malloc(B+1); memset(sqf,1,B+1); sqf[0]=0;
    for(uint64_t p=2;p*p<=B;p++){
        // mark multiples of p^2 (p prime or not, p^2 multiple => not squarefree)
        uint64_t p2=p*p;
        for(uint64_t m=p2;m<=B;m+=p2) sqf[m]=0;
    }
    uint64_t nb=0; for(uint64_t b=2;b<=B;b++) if(sqf[b]) nb++;
    uint32_t* bs = malloc(sizeof(uint32_t)*nb);
    long double* betald = malloc(sizeof(long double)*nb);
    uint64_t idx=0;
    for(uint64_t b=2;b<=B;b++) if(sqf[b]){
        bs[idx]=(uint32_t)b;
        betald[idx]=(long double)b*sqrtl((long double)b);
        idx++;
    }
    free(sqf);
    fprintf(stderr,"N=%llu B=%llu squarefree b>=2: %llu\n",
        (unsigned long long)N,(unsigned long long)B,(unsigned long long)nb);
    unsigned char* counts = malloc(CH);
    FILE* rec = recpath?fopen(recpath,"w"):NULL;
    if(rec) fprintf(rec,"n,h\n");
    uint64_t events=0, corrections=0;
    int globalmax=0; uint64_t argmax=0, nmaxcount=0;
    long hist[64]={0};
    for(uint64_t L=1; L<=N; L+=CH){
        uint64_t R = L+CH; if(R>N+1) R=N+1;
        memset(counts,0,R-L);
        for(uint64_t i=0;i<nb;i++){
            double be = (double)betald[i];
            // a_start approx: smallest a with a*be >= L
            uint64_t a = (uint64_t)((double)L/be);
            if(a<1) a=1;
            long double beld = betald[i];
            while((long double)a*beld < (long double)L) a++;
            while(a>1 && (long double)(a-1)*beld >= (long double)L) a--;
            for(;;a++){
                long double x = (long double)a*beld;
                if(x >= (long double)R) break;
                uint64_t n = (uint64_t)x;
                long double frac = x - (long double)n;
                if(frac < 1e-7L || frac > 1.0L-1e-7L){
                    corrections++;
                    unsigned __int128 v = (unsigned __int128)a*a*bs[i]*bs[i]*bs[i];
                    while(v < (unsigned __int128)n*n) n--;
                    while(v >= (unsigned __int128)(n+1)*(n+1)) n++;
                    if(n<L || n>=R) continue;
                }
                counts[n-L]++;
                events++;
            }
        }
        for(uint64_t n=L;n<R;n++){
            int h = counts[n-L]+1;
            fnv_byte((unsigned char)h); sha_byte((unsigned char)h);
            if(h<64) hist[h]++;
            if(h>=12) printf("HGE12 n=%llu h=%d\n",(unsigned long long)n,h);
            if(h>globalmax){ globalmax=h; argmax=n; nmaxcount=1;
                if(rec) fprintf(rec,"%llu,%d\n",(unsigned long long)n,h);
            } else if(h==globalmax) nmaxcount++;
        }
        fprintf(stderr,"chunk [%llu,%llu) done events=%llu max=%d\n",
            (unsigned long long)L,(unsigned long long)R,
            (unsigned long long)events,globalmax);
    }
    if(rec) fclose(rec);
    printf("N=%llu EVENTS=%llu CORRECTIONS=%llu MAXH=%d ARGMAX=%llu NMAX=%llu FNV1A64=%016llx\n",
        (unsigned long long)N,(unsigned long long)events,(unsigned long long)corrections,
        globalmax,(unsigned long long)argmax,(unsigned long long)nmaxcount,
        (unsigned long long)fnv);
    char shahex[65]; sha_final_hex(shahex); printf("SHA256_H=%s\n",shahex);
    printf("HIST"); for(int h=1;h<=globalmax;h++) printf(" %d:%ld",h,hist[h]); printf("\n");
    return 0;
}
