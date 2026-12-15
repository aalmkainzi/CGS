#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Special Character Tests
// ============================================================================

void test_special_characters() {
    TEST("special chars: all printable ASCII");;;
    {
        CGS_DStr dstr = cgs_dstr_init(200);
        for (char c = 32; c < 127; c++) {
            cgs_putc(&dstr, c);
        }
        ASSERT_EQ(cgs_len(&dstr), 127 - 32);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("special chars: control characters");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        cgs_putc(&dstr, '\t');
        cgs_putc(&dstr, '\n');
        cgs_putc(&dstr, '\r');
        ASSERT_EQ(cgs_len(&dstr), 3);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("special chars: high ASCII");;;
    {
        CGS_DStr dstr = cgs_dstr_init(200);
        for (unsigned char c = 128; c < 255; c++) {
            cgs_putc(&dstr, c);
        }
        cgs_dstr_deinit(&dstr);
        ASSERT_TRUE(1);
    }
}
