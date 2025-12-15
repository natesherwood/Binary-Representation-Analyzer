#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void print_binary64(long long n) {
    for (int i = 63; i >= 0; i--) {
        printf("%d", (int)((n >> i) & 1));
        if (i % 8 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}

void print_binary65(long long a, long long b) {
    unsigned long long ua = (unsigned long long)a;
    unsigned long long ub = (unsigned long long)b;
    unsigned long long low = ua + ub;
    unsigned long long carry = (low < ua) ? 1ULL : 0ULL;

    int bits[65];
    for (int i = 0; i < 64; i++) {
        bits[64 - i] = (int)((low >> i) & 1ULL);
    }
    bits[0] = (int)carry;

    printf("%d ", bits[0]);
    for (int i = 1; i < 65; i++) {
        printf("%d", bits[i]);
        if (i % 8 == 0 && i != 64) {
            printf(" ");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Please provide 2 numbers as inputs.\n");
        return 1;
    }

    char *endptr1, *endptr2;
    long long n1 = strtoll(argv[1], &endptr1, 10);
    long long n2 = strtoll(argv[2], &endptr2, 10);

    if (*endptr1 != '\0' || *endptr2 != '\0') {
        printf("Could not read inputs.\n");
        return 2;
    }

    print_binary64(n1);
    print_binary64(n2);

    long long sum = n1 + n2;
    if (((n1 > 0) && (n2 > 0) && (sum < 0)) ||
        ((n1 < 0) && (n2 < 0) && (sum > 0))) {
        print_binary65(n1, n2);
    } else {
        print_binary64(sum);
    }

    return 0;
}
