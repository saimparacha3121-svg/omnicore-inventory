/*
 * OmniCore — ISO C11 Arena-Backed FNV-1a Hash Cache Engine
 * Author: Saim Paracha | BS Artificial Intelligence @ NUST
 * O(1) zero-fragmentation in-memory SKU lookup tier for polyglot inventory systems
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define ARENA_CAPACITY 65536
#define BUCKET_COUNT   4096

typedef struct SkuEntry {
    char sku[32];
    char title[64];
    int32_t on_hand;
    double unit_price;
    struct SkuEntry *next;
} SkuEntry;

typedef struct {
    SkuEntry pool[ARENA_CAPACITY];
    size_t used;
    SkuEntry *buckets[BUCKET_COUNT];
} ArenaHashCache;

uint32_t fnv1a_32(const char *key) {
    uint32_t hash = 2166136261u;
    while (*key) {
        hash ^= (uint8_t)(*key++);
        hash *= 16777619u;
    }
    return hash;
}

void cache_init(ArenaHashCache *c) {
    c->used = 0;
    memset(c->buckets, 0, sizeof(c->buckets));
}

int cache_upsert(ArenaHashCache *c, const char *sku, const char *title, int32_t qty, double price) {
    uint32_t slot = fnv1a_32(sku) & (BUCKET_COUNT - 1);
    for (SkuEntry *cur = c->buckets[slot]; cur; cur = cur->next) {
        if (strcmp(cur->sku, sku) == 0) {
            cur->on_hand = qty;
            cur->unit_price = price;
            return 1;
        }
    }
    if (c->used >= ARENA_CAPACITY) return 0;
    SkuEntry *node = &c->pool[c->used++];
    strncpy(node->sku, sku, sizeof(node->sku) - 1);
    strncpy(node->title, title, sizeof(node->title) - 1);
    node->on_hand = qty;
    node->unit_price = price;
    node->next = c->buckets[slot];
    c->buckets[slot] = node;
    return 1;
}

const SkuEntry *cache_lookup(const ArenaHashCache *c, const char *sku) {
    uint32_t slot = fnv1a_32(sku) & (BUCKET_COUNT - 1);
    for (const SkuEntry *cur = c->buckets[slot]; cur; cur = cur->next) {
        if (strcmp(cur->sku, sku) == 0) return cur;
    }
    return NULL;
}

static ArenaHashCache g_cache;

int main(void) {
    cache_init(&g_cache);
    cache_upsert(&g_cache, "BLK-500G-POUCH", "Blackford Premium Black Tea 500g", 640, 950.0);
    cache_upsert(&g_cache, "ARP-KENYA-BP1",  "ARP Kenyan Grade BP1 Wholesale Sack", 185, 48500.0);
    cache_upsert(&g_cache, "MG-CH4-SENSOR",  "Optical Methane Telemetry Unit", 42, 18200.0);

    char buf[32];
    clock_t t0 = clock();
    for (int i = 0; i < 50000; i++) {
        snprintf(buf, sizeof(buf), "SKU-BENCH-%05d", i);
        cache_upsert(&g_cache, buf, "Indexed Inventory Item", 100 + (i % 50), 250.0);
    }
    double ms = ((double)(clock() - t0) * 1000.0) / CLOCKS_PER_SEC;

    const SkuEntry *hit = cache_lookup(&g_cache, "BLK-500G-POUCH");
    printf("[OmniCore Arena Cache] Indexed %zu SKUs in %.2f ms (0 malloc/free leaks)\n", g_cache.used, ms);
    if (hit) {
        printf("O(1) HIT -> %s | %s | Qty: %d | PKR %.2f | Digest: 0x%08X\n",
               hit->sku, hit->title, hit->on_hand, hit->unit_price, fnv1a_32(hit->sku));
    }
    return 0;
}
