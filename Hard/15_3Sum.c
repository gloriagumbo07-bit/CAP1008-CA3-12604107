/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
#include <stdlib.h>

int compare(const void *a, const void *b) {
    int x = *(int *)a;
    int y = *(int *)b;

    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize,
               int** returnColumnSizes) {

    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (numsSize < 3)
        return NULL;

    qsort(nums, numsSize, sizeof(int), compare);

    int capacity = 16;

    int **result = malloc(capacity * sizeof(int *));
    *returnColumnSizes = malloc(capacity * sizeof(int));

    for (int i = 0; i < numsSize - 2; i++) {

        // Skip duplicate first numbers
        if (i > 0 && nums[i] == nums[i - 1])
            continue;

        // If the first number is positive, no solution exists
        if (nums[i] > 0)
            break;

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {

            long long sum = (long long)nums[i] + nums[left] + nums[right];

            if (sum == 0) {

                if (*returnSize == capacity) {
                    capacity *= 2;

                    result = realloc(result, capacity * sizeof(int *));
                    *returnColumnSizes = realloc(
                        *returnColumnSizes, capacity * sizeof(int)
                    );
                }

                result[*returnSize] = malloc(3 * sizeof(int));

                result[*returnSize][0] = nums[i];
                result[*returnSize][1] = nums[left];
                result[*returnSize][2] = nums[right];

                (*returnColumnSizes)[*returnSize] = 3;
                (*returnSize)++;

                left++;
                right--;

                // Skip duplicate second numbers
                while (left < right && nums[left] == nums[left - 1])
                    left++;

                // Skip duplicate third numbers
                while (left < right && nums[right] == nums[right + 1])
                    right--;

            }
            else if (sum < 0) {
                left++;
            }
            else {
                right--;
            }
        }
    }

    return result;
}
