#include "avlset.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (set == NULL) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }

    char command[32];
    int32_t value = 0;
    int32_t second = 0;
    uint32_t k = 0;

    while (scanf("%31s", command) == 1) {
        if (strcmp(command, "INSERT") == 0) {
            if (scanf("%" SCNd32, &value) != 1) {
                break;
            }
            avlset_insert(set, value);
        } else if (strcmp(command, "DELETE") == 0) {
            if (scanf("%" SCNd32, &value) != 1) {
                break;
            }
            avlset_delete(set, value);
        } else if (strcmp(command, "EXISTS") == 0) {
            if (scanf("%" SCNd32, &value) != 1) {
                break;
            }
            printf("%s\n", avlset_exists(set, value) ? "true" : "false");
        } else if (strcmp(command, "NEXT") == 0) {
            if (scanf("%" SCNd32, &value) != 1) {
                break;
            }
            if (avlset_next(set, value, &second)) {
                printf("%" PRId32 "\n", second);
            } else {
                printf("none\n");
            }
        } else if (strcmp(command, "PREV") == 0) {
            if (scanf("%" SCNd32, &value) != 1) {
                break;
            }
            if (avlset_prev(set, value, &second)) {
                printf("%" PRId32 "\n", second);
            } else {
                printf("none\n");
            }
        } else if (strcmp(command, "KTH") == 0) {
            if (scanf("%" SCNu32, &k) != 1) {
                break;
            }
            if (avlset_kth(set, k, &value)) {
                printf("%" PRId32 "\n", value);
            } else {
                printf("none\n");
            }
        } else if (strcmp(command, "RANK") == 0) {
            if (scanf("%" SCNd32, &value) != 1) {
                break;
            }
            printf("%" PRIu32 "\n", avlset_rank(set, value));
        } else if (strcmp(command, "RANGE_COUNT") == 0) {
            if (scanf("%" SCNd32 " %" SCNd32, &value, &second) != 2) {
                break;
            }
            printf("%" PRIu32 "\n", avlset_range_count(set, value, second));
        }
    }

    avlset_destroy(set);

    return EXIT_SUCCESS;
}
