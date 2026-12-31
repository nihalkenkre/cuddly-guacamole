#pragma once

#define DX_CHECK_TEST(expr) \
    result = expr; \
    if (FAILED(result)) \
        printf("%s failed with %d at %s:%d\n", #expr, result, __FILE__, __LINE__);
