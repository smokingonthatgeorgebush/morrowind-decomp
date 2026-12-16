// std::_Unguarded_partition for four-byte elements, with a comparison function pointer.
typedef bool (*PartitionCompare)(int, int);

int* UnguardedPartition(int* piFirst, int* piLast, int iPivot, PartitionCompare pfnLess) {
    for (;;) {
        while (pfnLess(*piFirst, iPivot)) ++piFirst;
        --piLast;
        while (pfnLess(iPivot, *piLast)) --piLast;
        if (piLast <= piFirst) return piFirst;
        int iTemp = *piFirst;
        *piFirst = *piLast;
        *piLast = iTemp;
        ++piFirst;
    }
}

// std::_Unguarded_linear_insert for four-byte elements.
void UnguardedLinearInsert(int* piLast, int iValue, PartitionCompare pfnLess) {
    int* piNext = piLast - 1;
    while (pfnLess(iValue, *piNext)) {
        *piLast = *piNext;
        piLast = piNext;
        --piNext;
    }
    *piLast = iValue;
}
