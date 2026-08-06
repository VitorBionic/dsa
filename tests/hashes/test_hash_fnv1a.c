#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "hashes/hash_fnv1a.h"

#if SIZE_MAX == UINT32_MAX

#define FNV_OFFSET_BASIS 0x811C9DC5U

#elif SIZE_MAX == UINT64_MAX

#define FNV_OFFSET_BASIS 0xCBF29CE484222325ULL

#else
#error "Unsupported size_t width."
#endif

static void test_same_string_same_hash(void);
static void test_different_strings_different_hash(void);
static void test_empty_string(void);
static void test_long_string(void);
static void test_small_change_changes_hash(void);
static void test_case_sensitive(void);

int main(void) {

    test_same_string_same_hash();
    test_different_strings_different_hash();
    test_empty_string();
    test_long_string();
    test_small_change_changes_hash();
    test_case_sensitive();

    puts("All FNV1A hash tests passed!");

    return 0;
}

static void test_same_string_same_hash(void) {

    unsigned int h1 = hash_fnv1a_str("hello");
    unsigned int h2 = hash_fnv1a_str("hello");

    assert(h1 == h2);
}

static void test_different_strings_different_hash(void) {

    unsigned int h1 = hash_fnv1a_str("hello");
    unsigned int h2 = hash_fnv1a_str("world");

    assert(h1 != h2);
}

static void test_empty_string(void) {

    assert(hash_fnv1a_str("") == FNV_OFFSET_BASIS);
}

static void test_long_string(void) {

    char str[1024];

    memset(str, 'A', sizeof(str) - 1);
    str[sizeof(str) - 1] = '\0';

    unsigned int h = hash_fnv1a_str(str);

    (void)h;
}

static void test_small_change_changes_hash(void) {

    unsigned int h1 = hash_fnv1a_str("abcdef");
    unsigned int h2 = hash_fnv1a_str("abcdeg");

    assert(h1 != h2);
}

static void test_case_sensitive(void) {

    assert(hash_fnv1a_str("hello") != hash_fnv1a_str("Hello"));
}
