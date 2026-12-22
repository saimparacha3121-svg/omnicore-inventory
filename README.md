# OmniCore — Polyglot Enterprise Inventory & Arena Hash-Cache

> **Zero-Allocation ISO C11 FNV-1a Cache (`O(1)` Lookup) + C# / Java Service Layer**  
> *Author: **Saim Paracha** · BS Artificial Intelligence @ NUST (NBC Quetta)*

[![C11](https://img.shields.io/badge/Core_Cache-ISO_C11_FNV--1a-3DDC97?style=for-the-badge&logo=c&logoColor=0B0B0D)](./arena_hash_cache.c)
[![C#](https://img.shields.io/badge/Service_Tier-C%23_.NET_8-FFB547?style=for-the-badge&logo=dotnet&logoColor=0B0B0D)](./BillingSyncService.cs)
[![Live Demo](https://img.shields.io/badge/Interactive_Probe-Run_Live_on_Portfolio-FF5B1F?style=for-the-badge&logo=googlechrome&logoColor=white)](https://saimparacha3121-svg.github.io/portfolio/projects.html#omnicore)

---

## Architecture

**OmniCore** eliminates repeated database round-trips on high-frequency warehouse SKU reads by pairing a contiguous, zero-fragmentation **ISO C11 Arena Hash Table** (`arena_hash_cache.c`) with typed **C# .NET** transactional billing services (`BillingSyncService.cs`).

```mermaid
flowchart LR
    UI["Executive HTML5 Portal"] --> SVC["C# .NET / Java Business Tier"]
    SVC --> CACHE["ISO C11 FNV-1a Arena Cache (0.04 ms HIT)"]
    CACHE -. "Write-Through / Cache Miss" .-> DB[("Relational SQL Storage")]
```

### Engineering Highlights
- **Zero Heap Fragmentation:** Pre-allocates a contiguous `65,536`-node static arena (`0` runtime `malloc`/`free` calls on hot paths).
- **32-Bit FNV-1a Digest:** Bitmask slot resolution (`hash & (4096 - 1)`) indexes **50,000+ SKUs in < 8 ms** with `O(1)` average lookup time.
- **Typed Transactional Sync:** Clean C# `.NET` batch order aggregation with `decimal` financial precision.

---

## Compile & Benchmark

```bash
gcc -std=c11 -O3 arena_hash_cache.c -o omnicore_cache
./omnicore_cache
```

### Live Interactive FNV-1a Probe
Test real-time 32-bit FNV-1a hex hashing and arena bucket probing in your browser:  
**[https://saimparacha3121-svg.github.io/portfolio/projects.html#omnicore](https://saimparacha3121-svg.github.io/portfolio/projects.html#omnicore)**