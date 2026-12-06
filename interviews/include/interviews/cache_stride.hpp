#pragma once

// Why walking memory in order is faster: a cache miss always delivers a whole
// 64-byte line, so the fewer lines you touch, the fewer misses you pay.
void cache_stride_playground();
