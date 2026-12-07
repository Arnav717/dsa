import type { Trace } from './types';
import { binarySearch } from './binary-search';
import { findFirstLast } from './find-first-last';
import { searchRotated } from './search-rotated';
import { capacityToShip } from './capacity-to-ship';

/** Traces added by batch "bs". Key = page slug. */
export const traces: Record<string, Trace> = {
	'binary-search': binarySearch,
	'find-first-and-last-position-of-element-in-sorted-array': findFirstLast,
	'search-in-rotated-sorted-array': searchRotated,
	'capacity-to-ship-packages-within-d-days': capacityToShip,
};
