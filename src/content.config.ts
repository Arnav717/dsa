import { defineCollection } from 'astro:content';
import { z } from 'astro/zod';
import { docsLoader } from '@astrojs/starlight/loaders';
import { docsSchema } from '@astrojs/starlight/schema';

export const collections = {
	docs: defineCollection({
		loader: docsLoader(),
		schema: docsSchema({
			extend: z.object({
				/** LeetCode problem number. */
				lc: z.number().optional(),
				/** Main link to solve the problem (LeetCode first). */
				link: z.string().url().optional(),
				/** Extra link: GeeksforGeeks / Coding Ninjas / takeUforward. */
				gfg: z.string().url().optional(),
				difficulty: z.enum(['easy', 'medium', 'hard']).optional(),
				/** Short pattern name, shown as a chip. */
				pattern: z.string().optional(),
				tags: z.array(z.string()).optional(),
				/** Amazon-tagged (from my tracker). */
				amazon: z.boolean().optional(),
				/** Best time / space, shown in the header and the /problems table. */
				time: z.string().optional(),
				space: z.string().optional(),
				/** Source note(s) in the vault, for my own reference. */
				source: z.array(z.string()).optional(),
			}),
		}),
	}),
};
