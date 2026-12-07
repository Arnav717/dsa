// @ts-check
import { defineConfig } from 'astro/config';
import starlight from '@astrojs/starlight';
import react from '@astrojs/react';
import starlightSidebarTopics from 'starlight-sidebar-topics';
import { TOPICS } from './src/data/topics.mjs';
import { readdirSync, existsSync } from 'node:fs';

/** Hide sidebar groups that have no pages yet. */
const hasPages = (dir) => existsSync(dir) && readdirSync(dir).some((f) => /\.mdx?$/.test(f));

export default defineConfig({
	site: 'https://dsa.vontrix.dev',
	prefetch: { prefetchAll: true, defaultStrategy: 'hover' },
	experimental: { clientPrerender: true },
	integrations: [
		react(),
		starlight({
			title: 'dsa',
			description: 'DSA notes, problem by problem. Plain-language explanations, every approach in C++, dry runs and step-through visualizations.',
			logo: { src: './src/assets/logo.svg', replacesTitle: false },
			favicon: '/favicon.svg',
			social: [{ icon: 'github', label: 'GitHub', href: 'https://github.com/Arnav717/dsa' }],
			customCss: [
				'@fontsource-variable/geist',
				'@fontsource-variable/geist-mono',
				'./src/styles/theme.css',
				'./src/styles/dsa.css',
			],
			components: {
				ThemeProvider: './src/components/overrides/ThemeProvider.astro',
				ThemeSelect: './src/components/overrides/Empty.astro',
				PageTitle: './src/components/overrides/PageTitle.astro',
				Header: './src/components/overrides/Header.astro',
				Hero: './src/components/overrides/Hero.astro',
			},
			expressiveCode: {
				themes: ['github-dark-default'],
				styleOverrides: {
					borderRadius: '8px',
					borderColor: 'var(--sd-line)',
					codeFontFamily: "'Geist Mono Variable', ui-monospace, monospace",
					codeFontSize: '0.85rem',
					codeBackground: '#111111',
					frames: {
						shadowColor: 'transparent',
						editorTabBarBackground: '#0a0a0a',
						editorActiveTabBackground: '#111111',
						editorActiveTabIndicatorTopColor: 'transparent',
						editorActiveTabIndicatorBottomColor: '#ededed',
						terminalTitlebarBackground: '#0a0a0a',
						terminalBackground: '#111111',
					},
				},
			},
			lastUpdated: false,
			pagination: true,
			plugins: [
				starlightSidebarTopics(
					[
						{
							label: 'Start here',
							link: '/start/introduction/',
							items: [{ label: 'Start here', items: [{ autogenerate: { directory: 'start' } }] }],
						},
						...TOPICS.map((t) => ({
							label: t.name,
							link: `/${t.slug}/`,
							items: [
								{ label: 'Overview', link: `/${t.slug}/` },
								...t.groups.filter((g) => hasPages(`./src/content/docs/${t.slug}/${g.slug}`)).map((g) => ({
									label: g.name,
									items: [{ autogenerate: { directory: `${t.slug}/${g.slug}` } }],
								})),
							],
						})),
					],
					{ exclude: ['/', '/problems', '/topics', '/problems/', '/topics/'] },
				),
			],
		}),
	],
});
