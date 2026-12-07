import type { Trace } from './types';
import { twoSum } from './two-sum';
import { trappingRainWater } from './trapping-rain-water';
import { koko } from './koko';
import { rottenOranges } from './rotten-oranges';
import { longestSubstring } from './longest-substring';

/** name used in MDX: <Stepper client:visible trace="two-sum" /> */
export const TRACES: Record<string, Trace> = {
	'two-sum': twoSum,
	'trapping-rain-water': trappingRainWater,
	koko: koko,
	'rotten-oranges': rottenOranges,
	'longest-substring': longestSubstring,
};
