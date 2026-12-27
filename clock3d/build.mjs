import { build } from 'esbuild';
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';

mkdirSync('out', { recursive: true });
const html = readFileSync('index.html', 'utf8');
const moduleTag = /<script type="module">([\s\S]+?)<\/script>/;
const license = readFileSync('node_modules/three/LICENSE', 'utf8');
writeFileSync('out/page.html', html.replace(moduleTag, '') + `<template>${license}</template>`);
await build({
  stdin: { contents: html.match(moduleTag)[1], resolveDir: process.cwd() },
  bundle: true, minify: true, loader: { '.glb': 'binary' },
  outfile: 'out/viewer.js'
});
