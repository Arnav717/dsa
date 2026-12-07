import { cap, need, parseArgs, parseIntArray, type Step, type Trace } from './types';

const code = [
	'long long hoursAt(vector<int>& piles, int k) {',
	'    long long h = 0;',
	'    for (int p : piles) h += p / k + (p % k != 0);   // ceil(p / k)',
	'    return h;',
	'}',
	'int minEatingSpeed(vector<int>& piles, int h) {',
	'    int lo = 1, hi = *max_element(piles.begin(), piles.end());',
	'    int ans = hi;',
	'    while (lo <= hi) {',
	'        int mid = lo + (hi - lo) / 2;',
	'        if (hoursAt(piles, mid) <= h) {',
	'            ans = mid;      // mid works, try slower',
	'            hi = mid - 1;',
	'        } else {',
	'            lo = mid + 1;   // too slow, eat faster',
	'        }',
	'    }',
	'    return ans;',
	'}',
];

export const koko: Trace = {
	title: 'Koko Eating Bananas · binary search on the speed',
	input: 'piles = [3,6,7,11], h = 8',
	hint: 'Format: piles = [30,11,23,4,20], h = 6. Max pile 30 so the speed row fits.',
	code,
	run(input) {
		const a = parseArgs(input);
		const piles = cap(parseIntArray(need(a, 'piles'), 'piles'), 10, 'piles');
		const h = Number(need(a, 'h'));
		if (!piles.length || piles.some((p) => p < 1)) throw new Error('piles must be positive');
		const hi0 = Math.max(...piles);
		if (hi0 > 30) throw new Error('keep piles ≤ 30 so every speed fits on screen');
		if (!Number.isInteger(h) || h < piles.length) throw new Error(`h must be ≥ number of piles (${piles.length})`);
		const speeds = Array.from({ length: hi0 }, (_, i) => i + 1);
		const steps: Step[] = [];
		let lo = 1, hi = hi0, ans = hi0;
		const tones = (mid?: number, ok?: boolean) => {
			const t: Record<number, 'dim' | 'active' | 'match' | 'bad' | 'window'> = {};
			speeds.forEach((s, i) => (t[i] = s < lo || s > hi ? 'dim' : 'window'));
			if (mid !== undefined) t[mid - 1] = ok === undefined ? 'active' : ok ? 'match' : 'bad';
			return t;
		};
		steps.push({
			note: `Any speed from 1 to max pile (${hi0}) is a candidate. Speed ${hi0} always works (one hour per pile). Find the smallest that still finishes in ${h} hours.`,
			line: 6,
			array: { label: 'speed k (search space)', values: speeds, tone: tones(), pointers: [{ name: 'lo', at: lo - 1 }, { name: 'hi', at: hi - 1, color: '#f5a524' }] },
			array2: { label: 'piles', values: piles },
			vars: { lo, hi, h },
		});
		while (lo <= hi) {
			const mid = Math.floor(lo + (hi - lo) / 2);
			const per = piles.map((p) => Math.ceil(p / mid));
			const hours = per.reduce((x, y) => x + y, 0);
			const ok = hours <= h;
			steps.push({
				note: `mid = ${mid}. Hours per pile = ${per.map((x, i) => `⌈${piles[i]}/${mid}⌉=${x}`).join(', ')}. Total = ${hours} ${ok ? '≤' : '>'} ${h}.`,
				line: 10,
				array: { label: 'speed k (search space)', values: speeds, tone: tones(mid), pointers: [{ name: 'lo', at: lo - 1 }, { name: 'mid', at: mid - 1, color: '#45c46b' }, { name: 'hi', at: hi - 1, color: '#f5a524' }] },
				array2: { label: 'hours needed per pile at speed mid', values: per },
				vars: { lo, mid, hi, hours, h },
			});
			if (ok) {
				ans = mid;
				hi = mid - 1;
				steps.push({
					note: `${hours} hours is fine, so speed ${mid} works. Save it and look for a slower one: hi = ${hi}.`,
					line: 12,
					array: { label: 'speed k (search space)', values: speeds, tone: tones(mid, true), pointers: [{ name: 'lo', at: lo - 1 }, { name: 'hi', at: hi - 1, color: '#f5a524' }] },
					array2: { label: 'piles', values: piles },
					vars: { lo, hi, ans },
					result: String(ans),
				});
			} else {
				lo = mid + 1;
				steps.push({
					note: `${hours} hours is too many: speed ${mid} is too slow, and so is everything below it. lo = ${lo}.`,
					line: 14,
					array: { label: 'speed k (search space)', values: speeds, tone: tones(mid, false), pointers: [{ name: 'lo', at: lo - 1 }, { name: 'hi', at: hi - 1, color: '#f5a524' }] },
					array2: { label: 'piles', values: piles },
					vars: { lo, hi, ans },
					result: String(ans),
				});
			}
		}
		steps.push({ note: `lo > hi, the search space is empty. Smallest working speed = ${ans}.`, line: 17, array: { label: 'speed k', values: speeds, tone: { [ans - 1]: 'match' } }, array2: { label: 'piles', values: piles }, vars: { ans }, result: String(ans) });
		return steps;
	},
};
