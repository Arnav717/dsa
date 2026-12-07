/**
 * Site structure: topic -> groups (patterns). Folder layout under src/content/docs
 * follows this exactly: /<topic>/<group>/<problem>.mdx
 */
export const TOPICS = [
	{
		slug: 'arrays', name: 'Arrays & Hashing', short: 'Arrays',
		blurb: 'Scanning, counting with hash maps, prefix sums, Kadane and Moore voting, matrices.',
		groups: [
			{ slug: 'basics', name: 'Array basics' },
			{ slug: 'hashing', name: 'Hashing & counting' },
			{ slug: 'prefix-sum', name: 'Prefix sum' },
			{ slug: 'kadane-moore', name: 'Kadane & Moore voting' },
			{ slug: 'matrix', name: 'Matrix' },
		],
	},
	{
		slug: 'two-pointers', name: 'Two Pointers & Sliding Window', short: 'Two Pointers',
		blurb: 'Two indices that walk toward each other or together, and windows that grow and shrink.',
		groups: [
			{ slug: 'opposite-ends', name: 'Opposite ends' },
			{ slug: 'same-direction', name: 'Same direction' },
			{ slug: 'fixed-window', name: 'Fixed window' },
			{ slug: 'variable-window', name: 'Variable window' },
			{ slug: 'exactly-k', name: 'Exactly K (atMost trick)' },
		],
	},
	{
		slug: 'binary-search', name: 'Binary Search', short: 'Binary Search',
		blurb: 'Halve the search space every step: on sorted arrays, rotated arrays and on the answer itself.',
		groups: [
			{ slug: 'classic', name: 'Classic & bounds' },
			{ slug: 'rotated', name: 'Rotated arrays' },
			{ slug: 'on-answer', name: 'Binary search on answer' },
		],
	},
	{
		slug: 'linked-list', name: 'Linked List', short: 'Linked List',
		blurb: 'Pointer rewiring, slow and fast pointers, reversal, merging with a dummy node.',
		groups: [
			{ slug: 'basics', name: 'Basics' },
			{ slug: 'fast-slow', name: 'Fast & slow pointers' },
			{ slug: 'reversal', name: 'Reversal & rewiring' },
			{ slug: 'merge', name: 'Merge & dummy node' },
		],
	},
	{
		slug: 'stack-queue', name: 'Stack & Queue', short: 'Stack & Queue',
		blurb: 'LIFO and FIFO, bracket matching, simulation and monotonic stacks.',
		groups: [
			{ slug: 'implementation', name: 'Implementation' },
			{ slug: 'simulation', name: 'Matching & simulation' },
			{ slug: 'monotonic', name: 'Monotonic stack' },
		],
	},
	{
		slug: 'recursion', name: 'Recursion & Backtracking', short: 'Recursion',
		blurb: 'Solve a problem with a smaller copy of itself; try a choice, recurse, undo.',
		groups: [
			{ slug: 'basics', name: 'Recursion basics' },
			{ slug: 'backtracking', name: 'Backtracking' },
		],
	},
	{
		slug: 'bits', name: 'Bit Manipulation', short: 'Bits',
		blurb: 'AND, OR, XOR and shifts: power of two checks, set bits, XOR tricks and subsets.',
		groups: [
			{ slug: 'basics', name: 'Basics' },
			{ slug: 'problems', name: 'Problems' },
		],
	},
	{
		slug: 'greedy', name: 'Greedy & Intervals', short: 'Greedy',
		blurb: 'Take the best local choice when it provably leads to the best overall answer. Intervals.',
		groups: [
			{ slug: 'sort-pick', name: 'Sort & pick' },
			{ slug: 'jumps', name: 'Jump & reach' },
			{ slug: 'intervals', name: 'Intervals' },
		],
	},
	{
		slug: 'trees', name: 'Trees', short: 'Trees',
		blurb: 'Traversals, recursive DFS that returns values, level order, views, and binary search trees.',
		groups: [
			{ slug: 'traversals', name: 'Traversals' },
			{ slug: 'dfs', name: 'DFS problems' },
			{ slug: 'bfs-views', name: 'Level order & views' },
			{ slug: 'bst', name: 'Binary search tree' },
		],
	},
	{
		slug: 'graphs', name: 'Graphs', short: 'Graphs',
		blurb: 'Representations, BFS and DFS, spreading from many sources, and ordering with topological sort.',
		groups: [
			{ slug: 'basics', name: 'Basics & traversal' },
			{ slug: 'grid', name: 'Grids & multi-source BFS' },
			{ slug: 'topo-sort', name: 'Topological sort' },
		],
	},
	{
		slug: 'dp', name: 'Dynamic Programming', short: 'DP',
		blurb: 'Recursion + memory. From Fibonacci to knapsack: recurrence, memo, table, space optimization.',
		groups: [
			{ slug: 'basics', name: 'Introduction' },
			{ slug: '1d', name: '1D DP' },
			{ slug: 'grid', name: 'Grid DP' },
			{ slug: 'knapsack', name: 'Knapsack' },
		],
	},
	{
		slug: 'design', name: 'Design', short: 'Design',
		blurb: 'Build a data structure with given operations: LRU cache, min stack, queue from stacks.',
		groups: [{ slug: 'problems', name: 'Problems' }],
	},
	{
		slug: 'math', name: 'Math & Strings', short: 'Math',
		blurb: 'Digits, simulation and string processing problems.',
		groups: [
			{ slug: 'digits', name: 'Digits & math' },
			{ slug: 'strings', name: 'Strings & simulation' },
		],
	},
];
