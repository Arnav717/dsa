import type { Trace } from './types';
import { threeSum } from './3sum';
import { containerWithMostWater } from './container-with-most-water';
import { twoSumII } from './two-sum-ii';

/** Traces added by batch "tp". Key = page slug. */
export const traces: Record<string, Trace> = {
	'3sum': threeSum,
	'container-with-most-water': containerWithMostWater,
	'two-sum-ii-input-array-is-sorted': twoSumII,
};
