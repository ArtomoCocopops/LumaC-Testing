#ifndef LUMAC_H
#define LUMAC_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <math.h>
#define LUMAC_VERSION "0.3"
#define CW(...) printf(__VA_ARGS__)
static inline void CWL(const char *fmt, ...) { va_list ap; va_start(ap,fmt); vprintf(fmt,ap); va_end(ap); putchar('\n'); }
#define CRC() getchar()
static inline char *luma_read(FILE *f, bool line) {
 size_t n=0, cap=64; char *s=malloc(cap); int c; if(!s)return NULL;
 while((c=fgetc(f))!=EOF && (!line || c!='\n')) {
 if(n==cap-1){ if(cap>SIZE_MAX/2){free(s);return NULL;} cap*=2; char *p=realloc(s,cap); if(!p){free(s);return NULL;} s=p; } s[n++]=(char)c;
 } if(ferror(f)||(line && c==EOF && !n)){free(s);return NULL;} s[n]=0; return s;
}
static inline char *CR(void){fflush(stdout);return luma_read(stdin,true);}
static inline bool luma_end(const char *s){while(isspace((unsigned char)*s))++s;return !*s;}
static inline bool CRI(int *out){char *s=CR(),*e; if(!s||!out){free(s);return false;} errno=0;long v=strtol(s,&e,10);bool ok=e!=s&&!errno&&v>=INT_MIN&&v<=INT_MAX&&luma_end(e);if(ok)*out=(int)v;free(s);return ok;}
static inline bool CRD(double *out){char *s=CR(),*e;if(!s||!out){free(s);return false;}errno=0;double v=strtod(s,&e);bool ok=e!=s&&!errno&&luma_end(e);if(ok)*out=v;free(s);return ok;}
/* The default is intentionally malloc in version 0.3. */
static inline void *luma_alloc(size_t n, size_t z, bool zero) {
    if (z && n > SIZE_MAX / z) return NULL;
    return zero ? calloc(n, z) : malloc(n * z);
}
static inline void *luma_resize(void *p,size_t n,size_t z){return !n||(z&&n>SIZE_MAX/z)?NULL:realloc(p,n*z);}
#define LUMA_PICK(_1,_2,_3,NAME,...) NAME
#define LUMA_NEW2(T,n) luma_alloc((n),sizeof(T),false)
#define LUMA_NEW3(T,n,zero) luma_alloc((n),sizeof(T),(zero))
#define New(...) LUMA_PICK(__VA_ARGS__,LUMA_NEW3,LUMA_NEW2,unused)(__VA_ARGS__)
#define Resize(p,n) luma_resize((p),(n),sizeof(*(p)))
#define Free(p) do {free(p);(p)=NULL;} while(0)
#define Count(a) (sizeof(a)/sizeof((a)[0]))
#define Len(s) strlen(s)
/* Comparisons preserve C numeric conversions, and compare string contents.
   NULL strings sort before non-NULL strings. Operators are token arguments. */
#define LUMA_REL(a,b,op) (strcmp(op,"==")==0 ? (a)==(b) : \
    strcmp(op,"!=")==0 ? (a)!=(b) : strcmp(op,">")==0 ? (a)>(b) : \
    strcmp(op,"<")==0 ? (a)<(b) : strcmp(op,">=")==0 ? (a)>=(b) : \
    strcmp(op,"<=")==0 ? (a)<=(b) : false)
static inline bool luma_cmp_str(const char *a, const char *b, const char *op) {
    int c = a == b ? 0 : !a ? -1 : !b ? 1 : strcmp(a,b);
    return LUMA_REL(c,0,op);
}
#define LUMA_CMP(T,S) static inline bool luma_cmp_##S(T a,T b,const char *op) { return LUMA_REL(a,b,op); }
LUMA_CMP(int,i) LUMA_CMP(unsigned int,u) LUMA_CMP(long,l)
LUMA_CMP(unsigned long,ul) LUMA_CMP(long long,ll) LUMA_CMP(unsigned long long,ull)
LUMA_CMP(float,f) LUMA_CMP(double,d) LUMA_CMP(long double,ld)
#undef LUMA_CMP
#undef LUMA_REL
#define LUMA_EQ3(a,op,b) _Generic((1 ? (a) : (b)), \
    char*:luma_cmp_str, const char*:luma_cmp_str, void*:luma_cmp_str, \
    int:luma_cmp_i, unsigned int:luma_cmp_u, long:luma_cmp_l, unsigned long:luma_cmp_ul, \
    long long:luma_cmp_ll, unsigned long long:luma_cmp_ull, \
    float:luma_cmp_f, double:luma_cmp_d, long double:luma_cmp_ld)((a),(b),#op)
#define LUMA_EQ2(a,b) LUMA_EQ3(a,==,b)
#define Eq(...) LUMA_PICK(__VA_ARGS__,LUMA_EQ3,LUMA_EQ2,unused)(__VA_ARGS__)
static inline bool Contains(const char*a,const char*b){return a&&b&&strstr(a,b)!=NULL;}
static inline char *Join(const char*a,const char*b){if(!a||!b)return NULL;size_t x=strlen(a),y=strlen(b);if(x>=SIZE_MAX-y)return NULL;char *s=malloc(x+y+1);if(s){memcpy(s,a,x);memcpy(s+x,b,y+1);}return s;}
#define Swap(T,a,b) do {T *luma_a_=&(a),*luma_b_=&(b),luma_tmp_=*luma_a_;*luma_a_=*luma_b_;*luma_b_=luma_tmp_;} while(0)
static inline bool luma_write(const char *path,const char *s,const char *mode){FILE*f=fopen(path,mode);if(!f)return false;bool ok=fputs(s,f)>=0;return fclose(f)==0&&ok;}
static inline bool WriteFile(const char*p,const char*s){return luma_write(p,s,"w");}
static inline bool AppendFile(const char*p,const char*s){return luma_write(p,s,"a");}
static inline char *ReadFile(const char*p){FILE*f=fopen(p,"r");if(!f)return NULL;char*s=luma_read(f,false);if(fclose(f)!=0){free(s);return NULL;}return s;}
#define LUMA_MATH(T,S) static inline T luma_max_##S(T a,T b){return a>b?a:b;} static inline T luma_min_##S(T a,T b){return a<b?a:b;} static inline T luma_clamp_##S(T x,T a,T b){return x<a?a:x>b?b:x;}
LUMA_MATH(int,i) LUMA_MATH(unsigned int,u) LUMA_MATH(long,l) LUMA_MATH(unsigned long,ul) LUMA_MATH(long long,ll) LUMA_MATH(unsigned long long,ull) LUMA_MATH(float,f) LUMA_MATH(double,d) LUMA_MATH(long double,ld)
#undef LUMA_MATH
#define LUMA_SELECT(op,x) _Generic((x),int:luma_##op##_i,unsigned int:luma_##op##_u,long:luma_##op##_l,unsigned long:luma_##op##_ul,long long:luma_##op##_ll,unsigned long long:luma_##op##_ull,float:luma_##op##_f,double:luma_##op##_d,long double:luma_##op##_ld)
#define Max(a,b) LUMA_SELECT(max,(a)+(b))((a),(b))
#define Min(a,b) LUMA_SELECT(min,(a)+(b))((a),(b))
#define Clamp(x,a,b) LUMA_SELECT(clamp,(x)+(a)+(b))((x),(a),(b))
static inline unsigned int Abs(int x){return x<0?0u-(unsigned int)x:(unsigned int)x;}

/* Text and numeric conversions. Output arguments change only on success. */
static inline bool ToInt(const char *s, int *out) {
    if (!s || !out) return false;
    char *end;
    errno = 0;
    long n = strtol(s, &end, 10);
    if (errno || end == s || !luma_end(end) || n < INT_MIN || n > INT_MAX) return false;
    *out = (int)n;
    return true;
}
static inline bool ToDouble(const char *s, double *out) {
    if (!s || !out) return false;
    char *end;
    errno = 0;
    double n = strtod(s, &end);
    if (errno || end == s || !luma_end(end)) return false;
    *out = n;
    return true;
}
static inline bool ToFloat(const char *s, float *out) {
    if (!s || !out) return false;
    char *end;
    errno = 0;
    float n = strtof(s, &end);
    if (errno || end == s || !luma_end(end)) return false;
    *out = n;
    return true;
}
static inline bool CRF(float *out) {
    char *s = CR();
    bool ok = ToFloat(s, out);
    free(s);
    return ok;
}
static inline char *luma_format(const char *fmt, ...) {
    va_list ap, copy;
    va_start(ap, fmt);
    va_copy(copy, ap);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    char *s = n < 0 || (uintmax_t)n >= SIZE_MAX ? NULL : malloc((size_t)n+1);
    if (s && vsnprintf(s, (size_t)n+1, fmt, copy) != n) { free(s); s = NULL; }
    va_end(copy);
    return s;
}
#define LUMA_FORMAT(T,S,F) static inline char *luma_string_##S(T x) { return luma_format(F,x); }
LUMA_FORMAT(int,i,"%d") LUMA_FORMAT(unsigned int,u,"%u")
LUMA_FORMAT(long,l,"%ld") LUMA_FORMAT(unsigned long,ul,"%lu")
LUMA_FORMAT(long long,ll,"%lld") LUMA_FORMAT(unsigned long long,ull,"%llu")
LUMA_FORMAT(float,f,"%.9g") LUMA_FORMAT(double,d,"%.17g") LUMA_FORMAT(long double,ld,"%.21Lg")
#undef LUMA_FORMAT
#define ToString(x) LUMA_SELECT(string,+(x))(x)

static inline char *luma_copy_n(const char *s, size_t n) {
    if (n == SIZE_MAX) return NULL;
    char *p = malloc(n+1);
    if (p) { memcpy(p,s,n); p[n] = '\0'; }
    return p;
}
static inline char *Upper(const char *s) {
    if (!s) return NULL;
    char *p = luma_copy_n(s,strlen(s));
    if (p) for (size_t i=0;p[i];i++) p[i]=(char)toupper((unsigned char)p[i]);
    return p;
}
static inline char *Lower(const char *s) {
    if (!s) return NULL;
    char *p = luma_copy_n(s,strlen(s));
    if (p) for (size_t i=0;p[i];i++) p[i]=(char)tolower((unsigned char)p[i]);
    return p;
}
static inline char *Trim(const char *s) {
    if (!s) return NULL;
    while (isspace((unsigned char)*s)) s++;
    size_t n = strlen(s);
    while (n && isspace((unsigned char)s[n-1])) n--;
    return luma_copy_n(s,n);
}
static inline bool StartsWith(const char *s, const char *prefix) {
    return s && prefix && strncmp(s,prefix,strlen(prefix)) == 0;
}
static inline bool EndsWith(const char *s, const char *suffix) {
    if (!s || !suffix) return false;
    size_t n=strlen(s), k=strlen(suffix);
    return k<=n && strcmp(s+n-k,suffix)==0;
}
/* Replace all non-overlapping occurrences. Empty search is rejected. */
static inline char *Replace(const char *s, const char *from, const char *to) {
    if (!s || !from || !*from || !to) return NULL;
    size_t n=strlen(s), a=strlen(from), b=strlen(to), total=n;
    const char *p=s, *hit;
    while ((hit=strstr(p,from))) {
        if (b>a && total>SIZE_MAX-1-(b-a)) return NULL;
        total = b>=a ? total+(b-a) : total-(a-b);
        p=hit+a;
    }
    if (total==SIZE_MAX) return NULL;
    char *result=malloc(total+1), *out=result;
    if (!result) return NULL;
    p=s;
    while ((hit=strstr(p,from))) {
        size_t k=(size_t)(hit-p);
        memcpy(out,p,k); out+=k;
        memcpy(out,to,b); out+=b;
        p=hit+a;
    }
    strcpy(out,p);
    return result;
}
static inline void FreeSplit(char **parts, size_t count) {
    if (parts) for (size_t i=0;i<count;i++) free(parts[i]);
    free(parts);
}
/* Splits on a literal delimiter, retaining empty fields. */
static inline char **Split(const char *s, const char *delimiter, size_t *count) {
    if (!count) return NULL;
    *count=0;
    if (!s || !delimiter || !*delimiter) return NULL;
    size_t n=1, d=strlen(delimiter);
    const char *p=s, *hit;
    while ((hit=strstr(p,delimiter))) {
        if (n==SIZE_MAX) return NULL;
        n++; p=hit+d;
    }
    char **parts=New(char*,n,true);
    if (!parts) return NULL;
    p=s;
    for (size_t i=0;i<n;i++) {
        hit=strstr(p,delimiter);
        parts[i]=luma_copy_n(p,hit?(size_t)(hit-p):strlen(p));
        if (!parts[i]) { FreeSplit(parts,i); return NULL; }
        if (hit) p=hit+d;
    }
    *count=n;
    return parts;
}

/* File helpers. FileExists tests whether a file can be opened for reading. */
static inline bool FileExists(const char *path) {
    if (!path) return false;
    FILE *f=fopen(path,"rb");
    if (!f) return false;
    fclose(f);
    return true;
}
static inline bool DeleteFile(const char *path) {
    return path && remove(path)==0;
}

/* Non-cryptographic, inclusive integer range. Call srand to seed. */
static inline unsigned int luma_random_bit(void) {
    int r;
    do { r=rand(); } while (RAND_MAX%2==0 && r==RAND_MAX);
    return (unsigned int)r & 1u;
}
static inline int Random(int low, int high) {
    if (low>high) { int t=low; low=high; high=t; }
    unsigned int span=(unsigned int)high-(unsigned int)low;
    unsigned int mask=span;
    for (unsigned int shift=1;shift<sizeof(mask)*CHAR_BIT;shift*=2) mask|=mask>>shift;
    unsigned int v;
    do {
        v=0;
        for (unsigned int m=mask;m;m>>=1) v=(v<<1)|luma_random_bit();
    } while (v>span);
    if (low>=0) return low+(int)v;
    unsigned int zero=0u-(unsigned int)low;
    return v<zero ? low+(int)v : (int)(v-zero);
}

/* Numeric array functions. NaNs are sorted last. Sum/Average return long double. */
#define LUMA_ARRAY_OPS(T,S) \
static inline int luma_order_##S(const void *a,const void *b) { \
    T x=*(const T*)a, y=*(const T*)b; \
    if (isnan((long double)x)) return !isnan((long double)y); \
    if (isnan((long double)y)) return -1; \
    return (x>y)-(x<y); \
} \
static inline void luma_sort_##S(T *a,size_t n) { if (n>1) qsort(a,n,sizeof(T),luma_order_##S); } \
static inline long double luma_sum_##S(const T *a,size_t n) { long double sum=0; for(size_t i=0;i<n;i++) sum+=(long double)a[i]; return sum; } \
static inline long double luma_average_##S(const T *a,size_t n) { return n ? luma_sum_##S(a,n)/(long double)n : 0; }
LUMA_ARRAY_OPS(char,c) LUMA_ARRAY_OPS(signed char,sc) LUMA_ARRAY_OPS(unsigned char,uc)
LUMA_ARRAY_OPS(short,s) LUMA_ARRAY_OPS(unsigned short,us)
LUMA_ARRAY_OPS(int,i) LUMA_ARRAY_OPS(unsigned int,u)
LUMA_ARRAY_OPS(long,l) LUMA_ARRAY_OPS(unsigned long,ul)
LUMA_ARRAY_OPS(long long,ll) LUMA_ARRAY_OPS(unsigned long long,ull)
LUMA_ARRAY_OPS(float,f) LUMA_ARRAY_OPS(double,d) LUMA_ARRAY_OPS(long double,ld)
#undef LUMA_ARRAY_OPS
#define LUMA_ARR_SELECT(op,a) _Generic(*(a), \
 char:luma_##op##_c, signed char:luma_##op##_sc, unsigned char:luma_##op##_uc, \
 short:luma_##op##_s, unsigned short:luma_##op##_us, int:luma_##op##_i, \
 unsigned int:luma_##op##_u,long:luma_##op##_l,unsigned long:luma_##op##_ul, \
 long long:luma_##op##_ll,unsigned long long:luma_##op##_ull, \
 float:luma_##op##_f,double:luma_##op##_d,long double:luma_##op##_ld)
#define Sort(a,n) LUMA_ARR_SELECT(sort,a)((a),(n))
#define Sum(a,n) LUMA_ARR_SELECT(sum,a)((a),(n))
#define Average(a,n) LUMA_ARR_SELECT(average,a)((a),(n))
static inline void luma_reverse(void *p,size_t n,size_t width) {
    unsigned char *a=p;
    for(size_t i=0;i<n/2;i++) for(size_t j=0;j<width;j++) {
        unsigned char t=a[i*width+j];
        a[i*width+j]=a[(n-1-i)*width+j];
        a[(n-1-i)*width+j]=t;
    }
}
#define Reverse(a,n) luma_reverse((a),(n),sizeof(*(a)))

/* Growable, owning arrays. Use the same element type for Array/Push/At. */
typedef struct {
    void *data;
    size_t len, capacity, element_size;
} LumaArray;
#define Array(T) ((LumaArray){NULL,0,0,sizeof(T)})
static inline bool luma_push(LumaArray *a,const void *value,size_t width) {
    if (!a || !value || !width || width!=a->element_size || a->len==SIZE_MAX) return false;
    if (a->len==a->capacity) {
        size_t cap=a->capacity? a->capacity : 4;
        if (a->capacity) {
            if (cap>SIZE_MAX/2) return false;
            cap*=2;
        }
        void *p=luma_resize(a->data,cap,width);
        if (!p) return false;
        a->data=p; a->capacity=cap;
    }
    memcpy((unsigned char*)a->data+a->len*width,value,width);
    a->len++;
    return true;
}
#define Push(a,T,...) luma_push((a),(T[]){__VA_ARGS__},sizeof(T))
static inline bool luma_pop(LumaArray *a,void *out,size_t width) {
    if (!a || !out || !a->len || width!=a->element_size) return false;
    a->len--;
    memmove(out,(unsigned char*)a->data+a->len*width,width);
    return true;
}
#define Pop(a,out) luma_pop((a),(out),sizeof(*(out)))
#define At(a,T,i) (((T*)((a)->data))[(i)])
static inline void FreeArray(LumaArray *a) {
    if (!a) return;
    free(a->data);
    a->data=NULL; a->len=0; a->capacity=0;
}
#endif
