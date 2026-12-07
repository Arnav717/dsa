import type { Trace } from './types';
import { removeDuplicates } from './remove-duplicates-from-sorted-array';
import { moveZeroes } from './move-zeroes';
import { nextPermutation } from './next-permutation';
import { bestTimeStock } from './best-time-to-buy-and-sell-stock';

/** Traces added by batch "a1". Key = page slug. */
export const traces: Record<string, Trace> = {
	'remove-duplicates-from-sorted-array': removeDuplicates,
	'move-zeroes': moveZeroes,
	'next-permutation': nextPermutation,
	'best-time-to-buy-and-sell-stock': bestTimeStock,
};
