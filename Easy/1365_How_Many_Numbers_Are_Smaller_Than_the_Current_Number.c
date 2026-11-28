/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* smallerNumbersThanCurrent(int* nums, int numsSize, int* returnSize) {
    int count[101] = {0};

    // Count frequency of each number
    for (int i = 0; i < numsSize; i++) {
        count[nums[i]]++;
    }

    // Prefix sum: count[i] = numbers <= i
    for (int i = 1; i <= 100; i++) {
        count[i] += count[i - 1];
    }

    int* result = (int*)malloc(numsSize * sizeof(int));

    for (int i = 0; i < numsSize; i++) {
        if (nums[i] == 0)
            result[i] = 0;
        else
            result[i] = count[nums[i] - 1];
    }

    *returnSize = numsSize;
    return result;
}
