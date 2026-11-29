#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

constexpr size_t BUFFER_SIZE = (1 << 16);
static char buffer[BUFFER_SIZE + 512];

constexpr size_t MAX_DIGITS = 16;
static char number[MAX_DIGITS + 2] = "0000000000000000\n";
static char* start = number + MAX_DIGITS - 1;
static char* out = buffer;

static const char* const fifteen_pattern[] = {
    nullptr,
    nullptr,
    "Fizz\n",
    nullptr,
    "Buzz\n",
    "Fizz\n",
    nullptr,
    nullptr,
    "Fizz\n",
    "Buzz\n",
    nullptr,
    "Fizz\n",
    nullptr,
    nullptr,
    "FizzBuzz\n"
};

static inline void inc(void)
{
    char* p = number + MAX_DIGITS - 1;
    while (*p == '9') *p-- = '0';
    ++*p;
    if (p < start) start = p;
}

static inline void emit_number(void)
{
    inc();
    size_t length = (size_t)(number + MAX_DIGITS - start + 1);
    memcpy(out, start, length);
    out += length;
}

static inline void emit_fifteen(void)
{
    for (int i = 0; i < 15; i++) {
        const char* elem = fifteen_pattern[i];
        if (elem == nullptr) {
            emit_number();
        } else {
            size_t len = strlen(elem);
            memcpy(out, elem, len);
            inc();
            out += len;
        }
    }
}

static void flush(void)
{
    for (const char* p = buffer; p < out;) {
        ssize_t n = write(STDOUT_FILENO, p, (size_t)(out - p));
        if (n <= 0) exit(1);
        p += n;
    }
    out = buffer;
}

int main(void)
{
    for (int n = 1; n <= 1005 / 15; ++n) {
        emit_fifteen();
        if ((size_t)(out - buffer) >= BUFFER_SIZE) flush();
    }
    flush();
    return 0;
}
