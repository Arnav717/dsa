import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int daysNeeded(vector<int>& weights, int cap) {',
	'    int days = 1, load = 0;',
	'    for (int w : weights) {',
	"        if (load + w > cap) {   // this box doesn't fit today",
	"            days++;             // ship today's load, start a new day",
	'            load = 0;',
	'        }',
	'        load += w;',
	'    }',
	'    return days;',
	'}',
	'int shipWithinDays(vector<int>& weights, int days) {',
	'    int lo = *max_element(weights.begin(), weights.end());   // must lift the heaviest box',
	'    int hi = accumulate(weights.begin(), weights.end(), 0);  // everything in one day',
	'    int ans = hi;',
	'    while (lo <= hi) {',
	'        int mid = lo + (hi - lo) / 2;',
	'        if (daysNeeded(weights, mid) <= days) {',
	'            ans = mid;          // fits in time, try a smaller ship',
	'            hi = mid - 1;',
	'        } else {',
	'            lo = mid + 1;       // too many days, need a bigger ship',
	'        }',
	'    }',
	'    return ans;',
	'}',
];

/** day number (1-based) each box ships on with this capacity */
function split(weights: number[], c: number): number[] {
	let day = 1, load = 0;
	return weights.map((w) => {
		if (load + w > c) { day++; load = 0; }
		load += w;
		return day;
	});
}

export const capacityToShip: Trace = {
	title: 'Capacity To Ship Packages · binary search on capacity',
	input: 'weights = [1,2,3,4,5,6,7,8,9,10], days = 5',
	hint: 'Format: weights = [3,2,2,4,1,4], days = 3. Up to 14 boxes.',
	code,
	run(input) {
		const a = parseArgs(input);
		const weights = cap(parseIntArray(need(a, 'weights'), 'weights'), 14, 'weights');
		const days = Number(need(a, 'days'));
		if (!weights.length || weights.some((w) => w < 1)) throw new Error('weights must be positive');
		if (!Number.isInteger(days) || days < 1) throw new Error('days must be a positive integer');
		const steps: Step[] = [];
		let lo = Math.max(...weights), hi = weights.reduce((x, y) => x + y, 0), ans = hi;
		const dayTone = (d: number[]): Record<number, Tone> => {
			const t: Record<number, Tone> = {};
			d.forEach((x, i) => (t[i] = x % 2 ? 'window' : 'active'));
			return t;
		};
		steps.push({
			note: `The ship must carry the heaviest box (${lo}) and never needs more than the total (${hi}). Search capacities ${lo}..${hi} for the smallest that needs ≤ ${days} days.`,
			line: 13,
			array: { label: 'weights', values: weights },
			vars: { lo, hi, days },
		});
		while (lo <= hi) {
			const mid = lo + Math.floor((hi - lo) / 2);
			const d = split(weights, mid);
			const need = d[d.length - 1];
			const ok = need <= days;
			steps.push({
				note: `mid = ${mid}. Load boxes in order, starting a new day when the next box would go over ${mid}: ${need} day${need > 1 ? 's' : ''} (${need} ${ok ? '≤' : '>'} ${days}).`,
				line: 17,
				array: { label: `weights (colour = day, capacity ${mid})`, values: weights, tone: dayTone(d) },
				array2: { label: 'ships on day', values: d },
				vars: { lo, mid, hi, 'days needed': need, days },
			});
			if (ok) {
				ans = mid;
				hi = mid - 1;
				steps.push({ note: `Capacity ${mid} works. Save it and try a smaller ship: hi = ${hi}.`, line: 19, array: { label: 'weights', values: weights, tone: dayTone(d) }, array2: { label: 'ships on day', values: d }, vars: { lo, hi, ans }, result: String(ans) });
			} else {
				lo = mid + 1;
				steps.push({ note: `Capacity ${mid} is too small (${need} days). Every smaller ship is too small as well: lo = ${lo}.`, line: 21, array: { label: 'weights', values: weights, tone: dayTone(d) }, array2: { label: 'ships on day', values: d }, vars: { lo, hi, ans }, result: String(ans) });
			}
		}
		const d = split(weights, ans);
		steps.push({ note: `lo > hi. Smallest capacity = ${ans}.`, line: 24, array: { label: `weights (colour = day, capacity ${ans})`, values: weights, tone: dayTone(d) }, array2: { label: 'ships on day', values: d }, vars: { ans }, result: String(ans) });
		return steps;
	},
};
