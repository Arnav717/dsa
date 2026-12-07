import { cap, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int maxProfit(vector<int>& prices) {',
	'    int minPrice = INT_MAX, best = 0;',
	'    for (int i = 0; i < prices.size(); i++) {',
	'        minPrice = min(minPrice, prices[i]);           // cheapest day so far',
	'        best = max(best, prices[i] - minPrice);        // sell today?',
	'    }',
	'    return best;',
	'}',
];

export const bestTimeStock: Trace = {
	title: 'Best Time to Buy and Sell Stock · track the cheapest day',
	input: 'prices = [7,1,5,3,6,4]',
	hint: 'Up to 16 prices, e.g. prices = [7,6,4,3,1]',
	code,
	run(input) {
		const p = cap(parseIntArray(input, 'prices'), 16, 'prices');
		if (!p.length) throw new Error('prices needs at least one number');
		if (p.some((x) => x < 0)) throw new Error('prices cannot be negative');
		const steps: Step[] = [];
		let minI = -1, best = 0, buy = -1, sell = -1;
		steps.push({
			note: 'Walk the days left to right. Remember the cheapest price so far; each day ask "what if I sell today?"',
			line: 1,
			bars: { heights: p },
			vars: { minPrice: '∞', best: 0 },
			result: '0',
		});
		for (let i = 0; i < p.length; i++) {
			let newMin = false;
			if (minI === -1 || p[i] < p[minI]) { minI = i; newMin = true; }
			const profit = p[i] - p[minI];
			let improved = false;
			if (profit > best) { best = profit; buy = minI; sell = i; improved = true; }
			const tone: Record<number, Tone> = {};
			for (let k = 0; k < i; k++) tone[k] = 'dim';
			tone[minI] = 'warn';
			tone[i] = improved ? 'match' : newMin ? 'warn' : 'active';
			steps.push({
				note: newMin
					? `Day ${i}: price ${p[i]} is the cheapest so far, so this is the new best day to buy. Selling today gives 0.`
					: `Day ${i}: price ${p[i]}. Buying at ${p[minI]} (day ${minI}) and selling today gives ${profit}. ${improved ? `New best: ${best}.` : `Best stays ${best}.`}`,
				line: newMin ? 3 : 4,
				bars: { heights: p, tone, pointers: [{ name: 'i', at: i }, ...(minI !== i ? [{ name: 'min', at: minI, color: '#f5a524' }] : [])] },
				vars: { i, 'prices[i]': p[i], minPrice: p[minI], 'today\'s profit': profit, best },
				result: String(best),
			});
		}
		const fin: Record<number, Tone> = {};
		if (buy >= 0) { fin[buy] = 'warn'; fin[sell] = 'match'; }
		steps.push({
			note: best > 0 ? `Done. Buy on day ${buy} at ${p[buy]}, sell on day ${sell} at ${p[sell]}: profit ${best}.` : 'Done. Prices never rose after a buy, so the best is not to trade: 0.',
			line: 6,
			bars: { heights: p, tone: fin },
			vars: { best },
			result: String(best),
		});
		return steps;
	},
};
