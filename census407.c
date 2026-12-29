/* Erdős #407: exact census of ordered quadruples
 *   n = 2^a + 3^b + 2^c * 3^d,  a,b,c,d >= 0,
 * for n <= N (default 10^18).
 *
 * w(n) = number of ordered quadruples (a,b,c,d) with sum n.
 * v(n) = number of distinct unordered value triples {x,y,z} with
 *        x a power of 2, y a power of 3, z of the form 2^c 3^d,
 *        x + y + z = n (each triple counted once).
 *
 * Method: enumerate every term triple with sum <= N (each term is
 * >= 1, so each term <= N-2; the enumeration is therefore complete),
 * sort the sums, and read off w.  For v, sort the sorted value
 * triples (x<=y<=z) by (n,x,y) and deduplicate.  Integer arithmetic
 * only; overflow is checked with __int128 and explicit bounds.
 *
 * Usage: ./census407 [N]   (checkpoints at powers of ten <= N)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct { uint64_t n, x, y; } Trip; /* x<=y<=z, z=n-x-y */

static int cmp_u64(const void *pa, const void *pb) {
    uint64_t a = *(const uint64_t *)pa, b = *(const uint64_t *)pb;
    return (a > b) - (a < b);
}
static int cmp_trip(const void *pa, const void *pb) {
    const Trip *a = pa, *b = pb;
    if (a->n != b->n) return (a->n > b->n) - (a->n < b->n);
    if (a->x != b->x) return (a->x > b->x) - (a->x < b->x);
    return (a->y > b->y) - (a->y < b->y);
}

int main(int argc, char **argv) {
    uint64_t N = 1000000000000000000ULL;
    if (argc > 1) N = strtoull(argv[1], NULL, 10);
    if (N < 3) { fprintf(stderr, "N too small\n"); return 1; }

    /* term lists */
    uint64_t pow2[64], pow3[64], smooth[4096];
    int n2 = 0, n3 = 0, ns = 0;
    for (__int128 v = 1; v <= N - 2; v *= 2) pow2[n2++] = (uint64_t)v;
    for (__int128 v = 1; v <= N - 2; v *= 3) pow3[n3++] = (uint64_t)v;
    for (__int128 p3 = 1; p3 <= N - 2; p3 *= 3)
        for (__int128 v = p3; v <= N - 2; v *= 2) smooth[ns++] = (uint64_t)v;
    printf("N=%llu terms: pow2=%d pow3=%d smooth=%d\n",
           (unsigned long long)N, n2, n3, ns);

    size_t cap = (size_t)n2 * n3 * ns, cnt = 0;
    uint64_t *sums = malloc(cap * sizeof(uint64_t));
    Trip *trips = malloc(cap * sizeof(Trip));
    if (!sums || !trips) { fprintf(stderr, "oom\n"); return 1; }

    for (int i = 0; i < n2; i++)
        for (int j = 0; j < n3; j++) {
            __int128 xy = (__int128)pow2[i] + pow3[j];
            if (xy + 1 > N) continue;
            for (int k = 0; k < ns; k++) {
                __int128 s = xy + smooth[k];
                if (s > N) continue;
                uint64_t x = pow2[i], y = pow3[j], z = smooth[k], t;
                if (x > y) { t = x; x = y; y = t; }
                if (y > z) { t = y; y = z; z = t; }
                if (x > y) { t = x; x = y; y = t; }
                sums[cnt] = (uint64_t)s;
                trips[cnt].n = (uint64_t)s;
                trips[cnt].x = x;
                trips[cnt].y = y;
                cnt++;
            }
        }
    printf("quadruples=%zu\n", cnt);

    qsort(sums, cnt, sizeof(uint64_t), cmp_u64);
    qsort(trips, cnt, sizeof(Trip), cmp_trip);

    /* checkpoints: powers of ten from 10^6 to N, plus N itself */
    uint64_t ck[32]; int nck = 0;
    for (__int128 v = 1000000; v <= N; v *= 10) ck[nck++] = (uint64_t)v;
    if (nck == 0 || ck[nck - 1] != N) ck[nck++] = N;

    for (int c = 0; c < nck; c++) {
        uint64_t C = ck[c];
        /* w statistics over distinct n <= C */
        uint64_t quad = 0, distinct = 0, maxw = 0, argmax = 0, nargmax = 0;
        uint64_t dist[64] = {0}, largest_ge[64] = {0};
        for (size_t i = 0; i < cnt && sums[i] <= C; ) {
            size_t j = i;
            while (j < cnt && sums[j] == sums[i]) j++;
            uint64_t w = j - i;
            quad += w; distinct++;
            if (w < 64) dist[w]++;
            if (w > maxw) { maxw = w; argmax = sums[i]; nargmax = 1; }
            else if (w == maxw) nargmax++;
            for (uint64_t t = 2; t <= w && t < 64; t++)
                largest_ge[t] = sums[i];
            i = j;
        }
        /* v statistics: deduplicated triples grouped by n */
        uint64_t maxv = 0, argmaxv = 0, nargmaxv = 0, vdist[64] = {0};
        uint64_t vlargest_ge[64] = {0};
        for (size_t i = 0; i < cnt && trips[i].n <= C; ) {
            uint64_t n = trips[i].n, v = 0;
            size_t j = i;
            while (j < cnt && trips[j].n == n) {
                if (j == i || trips[j].x != trips[j-1].x ||
                    trips[j].y != trips[j-1].y) v++;
                j++;
            }
            if (v < 64) vdist[v]++;
            if (v > maxv) { maxv = v; argmaxv = n; nargmaxv = 1; }
            else if (v == maxv) nargmaxv++;
            for (uint64_t t = 2; t <= v && t < 64; t++)
                vlargest_ge[t] = n;
            i = j;
        }
        printf("C=%llu quad=%llu distinct=%llu maxw=%llu argmax=%llu "
               "nargmax=%llu maxv=%llu argmaxv=%llu nargmaxv=%llu\n",
               (unsigned long long)C, (unsigned long long)quad,
               (unsigned long long)distinct, (unsigned long long)maxw,
               (unsigned long long)argmax, (unsigned long long)nargmax,
               (unsigned long long)maxv, (unsigned long long)argmaxv,
               (unsigned long long)nargmaxv);
        printf("  wdist:");
        for (int w = 1; w < 64 && dist[w]; w++)
            printf(" %d:%llu", w, (unsigned long long)dist[w]);
        printf("\n  vdist:");
        for (int w = 1; w < 64 && vdist[w]; w++)
            printf(" %d:%llu", w, (unsigned long long)vdist[w]);
        printf("\n  largest w>=t:");
        for (int t = 2; t < 64 && largest_ge[t]; t++)
            printf(" %d:%llu", t, (unsigned long long)largest_ge[t]);
        printf("\n  largest v>=t:");
        for (int t = 2; t < 64 && vlargest_ge[t]; t++)
            printf(" %d:%llu", t, (unsigned long long)vlargest_ge[t]);
        printf("\n");
    }
    free(sums); free(trips);
    return 0;
}
