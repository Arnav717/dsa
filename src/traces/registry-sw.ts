import type { Trace } from './types';
import { maximumSumSubarrayOfSizeK } from './maximum-sum-subarray-of-size-k';
import { minimumSizeSubarraySum } from './minimum-size-subarray-sum';
import { maxConsecutiveOnesIII } from './max-consecutive-ones-iii';
import { minimumWindowSubstring } from './minimum-window-substring';

/** Traces added by batch "sw". Key = page slug. */
export const traces: Record<string, Trace> = {
	'maximum-sum-subarray-of-size-k': maximumSumSubarrayOfSizeK,
	'minimum-size-subarray-sum': minimumSizeSubarraySum,
	'max-consecutive-ones-iii': maxConsecutiveOnesIII,
	'minimum-window-substring': minimumWindowSubstring,
};
