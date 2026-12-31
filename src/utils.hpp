#pragma once

#define DX_CHECK(expr) \
    result = expr; \
    if (FAILED(result)) \
        printf("%s failed with %x at %s:%d\n", #expr, result, __FILE__, __LINE__);
