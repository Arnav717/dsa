import { cap, need, parseArgs, parseIntArray, type Step, type Trace } from './types';

const code = [
	'vector<int> twoSum(vector<int>& nums, int target) {',
	'    unordered_map<int, int> seen;   // value -> index',
	'    for (int i = 0; i < nums.size(); i++) {',
	'        int need = target - nums[i];',
	'        if (seen.count(need))',
	'            return {seen[need], i};',
	'        seen[nums[i]] = i;',
	'    }',
	'    return {};',
	'}',
];

export const twoSum: Trace = {
	title: 'Two Sum · one pass with a hash map',
	input: 'nums = [2,7,11,15], target = 9',
	hint: 'Format: nums = [3,2,4], target = 6',
	code,
	run(input) {
		const a = parseArgs(input);
		const nums = cap(parseIntArray(need(a, 'nums'), 'nums'), 14, 'nums');
		const target = Number(need(a, 'target'));
		if (!Number.isInteger(target)) throw new Error('target must be an integer');
		const steps: Step[] = [];
		const seen = new Map<number, number>();
		const entries = () => [...seen.entries()].map(([k, v]) => [String(k), v] as [string, number]);
		steps.push({
			note: `Empty map. We walk left to right; for each number we ask: "have I already seen the number that completes it to ${target}?"`,
			line: 1,
			array: { values: nums },
			map: { label: 'seen (value → index)', entries: [] },
			vars: { target },
		});
		for (let i = 0; i < nums.length; i++) {
			const want = target - nums[i];
			const tone: Record<number, 'done' | 'active'> = {};
			for (let k = 0; k < i; k++) tone[k] = 'done';
			tone[i] = 'active';
			steps.push({
				note: `i = ${i}: nums[i] = ${nums[i]}. Partner needed = ${target} − ${nums[i]} = ${want}.`,
				line: 3,
				array: { values: nums, tone, pointers: [{ name: 'i', at: i }] },
				map: { label: 'seen (value → index)', entries: entries() },
				vars: { target, i, 'nums[i]': nums[i], need: want },
			});
			if (seen.has(want)) {
				const j = seen.get(want)!;
				steps.push({
					note: `${want} is in the map at index ${j}. ${nums[j]} + ${nums[i]} = ${target}. Return [${j}, ${i}].`,
					line: 5,
					array: { values: nums, tone: { ...tone, [j]: 'match', [i]: 'match' }, pointers: [{ name: 'i', at: i }] },
					map: { label: 'seen (value → index)', entries: entries(), hot: String(want) },
					vars: { target, i, need: want },
					result: `[${j}, ${i}]`,
				});
				return steps;
			}
			seen.set(nums[i], i);
			steps.push({
				note: `${want} not seen yet. Remember ${nums[i]} at index ${i} so a later number can pair with it.`,
				line: 6,
				array: { values: nums, tone, pointers: [{ name: 'i', at: i }] },
				map: { label: 'seen (value → index)', entries: entries(), hot: String(nums[i]) },
				vars: { target, i, need: want },
			});
		}
		steps.push({ note: 'Loop ended: no pair adds up to the target.', line: 8, array: { values: nums }, map: { label: 'seen', entries: entries() }, result: '[]' });
		return steps;
	},
};
