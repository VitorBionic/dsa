#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "hashes/hash_djb2.h"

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

    puts("All DJB2 hash tests passed!");

    return 0;
}

static void test_same_string_same_hash(void) {

    unsigned int h1 = hash_djb2("hello");
    unsigned int h2 = hash_djb2("hello");

    assert(h1 == h2);
}

static void test_different_strings_different_hash(void) {

    unsigned int h1 = hash_djb2("hello");
    unsigned int h2 = hash_djb2("world");

    assert(h1 != h2);
}

static void test_empty_string(void) {

    assert(hash_djb2("") == 5381);
}

static void test_long_string(void) {

    char str[1024];

    memset(str, 'A', sizeof(str) - 1);
    str[sizeof(str) - 1] = '\0';

    unsigned int h = hash_djb2(str);

    (void)h;
}

static void test_small_change_changes_hash(void) {

    unsigned int h1 = hash_djb2("abcdef");
    unsigned int h2 = hash_djb2("abcdeg");

    assert(h1 != h2);
}

static void test_case_sensitive(void) {

    assert(hash_djb2("hello") != hash_djb2("Hello"));
}
