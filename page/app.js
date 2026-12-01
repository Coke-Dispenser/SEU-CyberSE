(() => {
  const catalog = window.SEUCatalog;
  const content = document.querySelector('#content');
  const input = document.querySelector('#search');
  const folderSvg = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M3 7.5V6a2 2 0 0 1 2-2h5l2 3h7a2 2 0 0 1 2 2v9a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2Z"/></svg>';
  const fileSvg = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M14 3H6a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V9Zm0 0v6h6M8 13h8M8 17h5"/></svg>';
  const encodePath = path => path.split('/').map(encodeURIComponent).join('/');
  const href = path => '#/' + encodePath(path);
  const fileHref = path => location.protocol === 'file:'
    ? new URL('../' + encodePath(path), document.baseURI).href
    : catalog.repository + '/blob/' + encodeURIComponent(catalog.branch) + '/' + encodePath(path);
  let current = null;
  function element(tag, className, text) {
    const node = document.createElement(tag);
    if (className) node.className = className;
    if (text !== undefined) node.textContent = text;
    return node;
  }
  function formatSize(size) {
    if (size < 1024) return size + ' B';
    if (size < 1024 ** 2) return (size / 1024).toFixed(1) + ' KB';
    return (size / 1024 ** 2).toFixed(1) + ' MB';
  }
  function empty(title, detail) {
    const node = element('div', 'empty');
    node.innerHTML = folderSvg;
    node.append(element('h2', '', title), element('p', '', detail));
    content.replaceChildren(node);
  }
  function renderItems() {
    const query = input.value.trim().toLocaleLowerCase();
    const entries = (current ? current.children : catalog.courses).filter(item => item.name.toLocaleLowerCase().includes(query));
    document.querySelector('#count').textContent = entries.length + (current ? ' 项' : ' 门课程');
    if (!entries.length) {
      empty(query ? '没有匹配的内容' : '此文件夹为空', query ? '试试其他关键词' : '暂无课程资料');
      return;
    }
    if (!current) {
      const grid = element('div', 'grid');
      for (const course of entries) {
        const card = element('a', 'course');
        card.href = href(course.path);
        const icon = element('img');
        icon.alt = '';
        icon.width = 104;
        icon.height = 104;
        icon.loading = 'lazy';
        icon.decoding = 'async';
        icon.addEventListener('error', () => {
          const fallback = element('div', 'placeholder');
          fallback.innerHTML = folderSvg;
          icon.replaceWith(fallback);
        }, { once: true });
        icon.src = course.icon;
        card.append(icon, element('span', 'course-label', course.name), element('span', 'course-meta', course.children.length ? course.children.length + ' 项' : '暂无资料'));
        grid.append(card);
      }
      content.replaceChildren(grid);
      const visibleIcons = [...grid.querySelectorAll('img')].filter(icon => {
        const bounds = icon.getBoundingClientRect();
        return bounds.top < window.innerHeight && bounds.bottom > 0
          && bounds.left < window.innerWidth && bounds.right > 0;
      });
      for (const icon of visibleIcons) icon.loading = 'eager';
      return;
    }
    const list = element('div', 'file-list');
    const header = element('div', 'list-header');
    header.append(element('span', '', '名称'), element('span', 'file-kind', '类型'), element('span', 'file-size', '大小'));
    list.append(header);
    for (const item of entries) {
      const row = element('a', 'file-row');
      row.href = item.type === 'directory' ? href(item.path) : fileHref(item.path);
      if (item.type === 'file') { row.target = '_blank'; row.rel = 'noopener noreferrer'; }
      const name = element('span', 'file-name');
      name.innerHTML = item.type === 'directory' ? folderSvg : fileSvg;
      name.firstElementChild.classList.add('file-symbol');
      if (item.type === 'file') name.firstElementChild.classList.add('document');
      name.append(element('span', '', item.name));
      row.append(name, element('span', 'file-kind', item.type === 'directory' ? '文件夹' : '文件'), element('span', 'file-size', item.type === 'directory' ? item.children.length + ' 项' : formatSize(item.size)));
      list.append(row);
    }
    content.replaceChildren(list);
  }
  function navigate() {
    input.value = '';
    let parts;
    try { parts = location.hash.replace(/^#\/?/, '').split('/').filter(Boolean).map(decodeURIComponent); }
    catch { empty('无法打开此路径', '目录链接格式有误'); return; }
    let siblings = catalog.courses;
    current = null;
    const breadcrumbs = document.querySelector('#breadcrumbs');
    const home = element('a', '', '全部课程');
    home.href = '#';
    breadcrumbs.replaceChildren(home);
    let path = '';
    for (const part of parts) {
      current = siblings.find(item => item.name === part && item.type === 'directory');
      if (!current) { document.querySelector('#title').textContent = '目录不存在'; document.querySelector('#count').textContent = ''; empty('找不到此文件夹', '请返回全部课程重新选择'); return; }
      path += (path ? '/' : '') + part;
      const crumb = element('a', 'current', part);
      crumb.href = href(path);
      breadcrumbs.append(element('span', 'divider', '/'), crumb);
      siblings = current.children;
    }
    document.querySelector('#title').textContent = current ? current.name : '课程资料';
    document.querySelector('#eyebrow').textContent = current ? '课程文件' : '按课程浏览';
    document.title = (current ? current.name : '课程资料') + ' · 东南大学网安';
    input.placeholder = current ? '搜索当前文件夹' : '搜索课程';
    renderItems();
  }
  input.addEventListener('input', renderItems);
  window.addEventListener('hashchange', navigate);
  navigate();
})();
