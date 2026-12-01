import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
const scriptRoot = path.dirname(fileURLToPath(import.meta.url));
const pageRoot = path.resolve(scriptRoot, '..');
const root = path.resolve(pageRoot, '..');
const courses = JSON.parse(fs.readFileSync(path.join(scriptRoot, 'courses.json'), 'utf8'));
const ignored = new Set(['.git', '.gitkeep', '.DS_Store', 'Thumbs.db']);
function scan(relative) {
  return fs.readdirSync(path.join(root, relative), { withFileTypes: true })
    .filter(entry => !ignored.has(entry.name) && !entry.isSymbolicLink())
    .map(entry => {
      const filePath = relative + '/' + entry.name;
      return entry.isDirectory()
        ? { name: entry.name, path: filePath, type: 'directory', children: scan(filePath) }
        : { name: entry.name, path: filePath, type: 'file', size: fs.statSync(path.join(root, filePath)).size };
    })
    .sort((a, b) => (a.type === b.type ? 0 : a.type === 'directory' ? -1 : 1) || a.name.localeCompare(b.name, 'zh-CN', { numeric: true }));
}
const catalog = {
  repository: 'https://github.com/Coke-Dispenser/SEU-CyberSE',
  branch: 'main',
  courses: courses.map(({ name, icon }) => ({ name, path: name, type: 'directory', icon, children: scan(name) }))
};
fs.writeFileSync(path.join(pageRoot, 'catalog.js'), 'window.SEUCatalog = ' + JSON.stringify(catalog).replaceAll('<', '\\u003c') + ';\n');
console.log('Built catalog for ' + catalog.courses.length + ' courses.');
