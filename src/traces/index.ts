import type { Trace } from './types';
import { twoSum } from './two-sum';
import { trappingRainWater } from './trapping-rain-water';
import { koko } from './koko';
import { rottenOranges } from './rotten-oranges';
import { longestSubstring } from './longest-substring';
import { traces as a1 } from './registry-a1';
import { traces as a2 } from './registry-a2';
import { traces as tp } from './registry-tp';
import { traces as sw } from './registry-sw';
import { traces as bs } from './registry-bs';
import { traces as ll } from './registry-ll';

/** name used in MDX: <Stepper client:visible trace="two-sum" /> */
export const TRACES: Record<string, Trace> = {
	'two-sum': twoSum,
	'trapping-rain-water': trappingRainWater,
	koko: koko,
	'rotten-oranges': rottenOranges,
	'longest-substring': longestSubstring,
	...a1,
	...a2,
	...tp,
	...sw,
	...bs,
	...ll,
};
