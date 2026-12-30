/*
 * solver.c - Reverse-engineer the unknown cache through the cache_* API.
 */

#include "solver.h"

#define MAX_E 16
#define POLICY_TRIALS 64

static int has_capacity_miss(uint32_t stride, int count)
{
    int i;
    int misses = 0;

    cache_flush();

    for (i = 0; i < count; ++i)
        (void)cache_load((uint32_t)i * stride);

    for (i = 0; i < count; ++i)
        misses += (cache_load((uint32_t)i * stride) == 0);

    return misses != 0;
}

static int detect_E(uint32_t stride)
{
    int n;

    /* The largest supported associativity is 16, so test through 17. */
    for (n = 1; n <= MAX_E + 1; ++n) {
        if (has_capacity_miss(stride, n))
            return n - 1;
    }

    return MAX_E;
}

static int detect_s(uint32_t block_size, int E)
{
    int k;

    /*
     * With E+1 blocks, a stride B*2^k causes a capacity miss only
     * once all addresses alias to one set.
     */
    for (k = 1; k <= 9; ++k) {
        uint32_t stride = block_size << k;

        if (has_capacity_miss(stride, E + 1))
            return k;
    }

    return 9;
}

static int detect_write_allocate(void)
{
    cache_flush();

    (void)cache_store(0);

    return cache_load(0) == 1;
}

/*
 * Distinguish LRU from FIFO by making the oldest line recently used,
 * then inserting one more line.
 *
 * LRU preserves line 0; FIFO evicts it.
 * Repeated trials also expose the varying victims of random replacement.
 */
static int detect_policy(uint32_t stride, int E)
{
    int trial;
    int first_hit = 0;
    int first_miss = 0;

    for (trial = 0; trial < POLICY_TRIALS; ++trial) {
        int i;
        int hit;

        cache_flush();

        for (i = 0; i < E; ++i)
            (void)cache_load((uint32_t)i * stride);

        (void)cache_load(0);
        (void)cache_load((uint32_t)E * stride);

        hit = cache_load(0);

        if (hit)
            ++first_hit;
        else
            ++first_miss;
    }

    if (first_miss == 0)
        return POLICY_LRU;

    if (first_hit == 0)
        return POLICY_FIFO;

    return POLICY_RANDOM;
}

void solve(void)
{
    int b = 0;
    int s;
    int E;
    int policy;
    int write_allocate;

    uint32_t block_size;
    uint32_t conflict_stride;

    /* The first power-of-two offset that misses is the block size. */
    cache_flush();

    (void)cache_load(0);

    while (b < 31 && cache_load((uint32_t)1u << b))
        ++b;

    block_size = (uint32_t)1u << b;

    /*
     * A stride of B*2^9 aliases one set for every supported s <= 9.
     */
    conflict_stride = block_size << 9;

    E = detect_E(conflict_stride);
    s = detect_s(block_size, E);

    write_allocate = detect_write_allocate();

    conflict_stride = block_size << s;

    policy = (E == 1)
           ? POLICY_LRU
           : detect_policy(conflict_stride, E);

    report(b, s, E, policy, write_allocate);
}

